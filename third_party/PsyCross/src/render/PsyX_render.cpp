#include "PsyX/PsyX_public.h"

#include "../platform.h"
#include "../gpu/PsyX_GPU.h"

#include "PsyX/PsyX_render.h"
#include "PsyX/PsyX_globals.h"
#include "PsyX/util/timer.h"

#include <assert.h>
#include <math.h>
#include <string.h>

#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#if defined(_LANGUAGE_C_PLUS_PLUS)||defined(__cplusplus)||defined(c_plusplus)
extern "C" {
#endif

	__declspec(dllexport) DWORD NvOptimusEnablement = 0x00000001;
	__declspec(dllexport) int AmdPowerXpressRequestHighPerformance = 1;

#if defined(_LANGUAGE_C_PLUS_PLUS)||defined(__cplusplus)||defined(c_plusplus)
}
#endif

#endif //def WIN32

#if defined(RENDERER_OGL)

#define USE_PBO					1
#define USE_OFFSCREEN_BLIT		1
#define USE_FRAMEBUFFER_BLIT	1

#else

// OpenGL ES/Web GL has slowdowns and doesn't allow GL_LUMINANCE_ALPHA format as framebuffer, so it's disabled
#define USE_PBO					(OGLES_VERSION == 3)
#define USE_OFFSCREEN_BLIT		(OGLES_VERSION == 3)
#define USE_FRAMEBUFFER_BLIT	(OGLES_VERSION == 3)

#endif

/* Tenchu port: OpenGL ES 2.0 has no glBlitFramebuffer, no read/draw framebuffers, no pixel buffers and
 * no vertex array objects. The game is drawn into a texture (the "scene" framebuffer, window sized,
 * RGBA8 + depth/stencil renderbuffers) instead of the window; every blit is a textured quad
 * (GR_BlitTexture), read-backs are glReadPixels(GL_RGBA, GL_UNSIGNED_BYTE) on the bound framebuffer,
 * and GR_SwapWindow draws the scene texture to the window. */
#define USE_SCENE_FBO			(!USE_FRAMEBUFFER_BLIT)
#if defined(RENDERER_OGLES) && (OGLES_VERSION == 2)
#define USE_VAO					0
#else
#define USE_VAO					1
#endif

extern SDL_Window* g_window;


#define MAX_NUM_VERTEX_BUFFERS		(2)
#define PSX_SCREEN_ASPECT	(240.0f / 320.0f)			// PSX screen is mapped always to this aspect

int g_PreviousBlendMode = BM_NONE;
int g_PreviousDepthMode = 0;
int g_PreviousStencilMode = 0;
int g_PreviousScissorState = 0;
int g_PreviousOffscreenState = 0;
RECT16 g_PreviousFramebuffer = { 0,0,0,0 };
RECT16 g_PreviousOffscreen = { 0,0,0,0 };

ShaderID g_PreviousShader = -1;

TextureID g_vramTexturesDouble[2];
TextureID g_vramTexture;
TextureID g_rgLutTexture;
int g_vramTextureIdx = 0;

TextureID g_fbTexture = -1;
TextureID g_offscreenRTTexture = -1;

TextureID g_whiteTexture = -1;
TextureID g_lastBoundTexture = -1;

int g_windowWidth = 0;
int g_windowHeight = 0;

int g_dbg_wireframeMode = 0;
int g_dbg_texturelessMode = 0;

int g_cfg_pgxpTextureCorrection = 1;
int g_cfg_pgxpZBuffer = 1;
int g_cfg_bilinearFiltering = 0;
float g_cfg_seamExpand = 0.0f;		// Tenchu port: opaque polygons grow by this many PSX pixels (PsyX_GPU.cpp)

int vram_need_update = 1;
int framebuffer_need_update = 0;

#if defined(__EMSCRIPTEN__) || defined(__RPI__) || defined(__ANDROID__)
#if defined(RENDERER_OGL)
#error It should not be enabled
#endif
#endif



#if USE_OPENGL
typedef struct
{
	GLenum fmt;
	GLuint* pbos;
	uint64_t num_pbos;
	uint64_t dx;
	uint64_t num_downloads;

	int width;
	int height;
	int nbytes; /* number of bytes in the pbo buffer. */
	unsigned char* pixels; /* the downloaded pixels. */
} GrPBO;

int PBO_Init(GrPBO* pbo, GLenum format, int w, int h, int num)
{
	if (pbo->pbos)
	{
		eprinterr("Already initialized. Not necessary to initialize again; or shutdown first.");
		return -1;
	}

	if (0 >= num)
	{
		eprinterr("Invalid number of PBOs: %d", num);
		return -2;
	}

	pbo->fmt = format;
	pbo->width = w;
	pbo->height = h;
	pbo->num_pbos = num;

#ifndef GL_BGR
#define GL_BGR 0x80E0
#endif

#ifndef GL_BGRA
#define GL_BGRA 0x80E1
#endif

#if USE_PBO
	if (GL_RED == pbo->fmt || GL_GREEN == pbo->fmt || GL_BLUE == pbo->fmt) {
		pbo->nbytes = pbo->width * pbo->height;
	}
	else if (GL_RGB == pbo->fmt || GL_BGR == pbo->fmt)
	{
		pbo->nbytes = pbo->width * pbo->height * 3;
	}
	else if (GL_RGBA == pbo->fmt || GL_BGRA == pbo->fmt) {
		pbo->nbytes = pbo->width * pbo->height * 4;
	}
	else
	{
		eprinterr("Unhandled pixel format, use GL_R, GL_RG, GL_RGB or GL_RGBA.");
		return -3;
	}

	if (pbo->nbytes == 0)
	{
		eprinterr("Invalid width or height given: %d x %d", pbo->width, pbo->height);
		return -4;
	}

	pbo->pbos = (GLuint*)malloc(sizeof(GLuint) * num);
	pbo->pixels = (u_char*)malloc(pbo->nbytes);

	glGenBuffers(num, pbo->pbos);
	for (int i = 0; i < num; ++i)
	{
		glBindBuffer(GL_PIXEL_PACK_BUFFER, pbo->pbos[i]);
		glBufferData(GL_PIXEL_PACK_BUFFER, pbo->nbytes, NULL, GL_STREAM_READ);
	}

	glBindBuffer(GL_PIXEL_PACK_BUFFER, 0);
#endif
	return 0;
}

void PBO_Destroy(GrPBO* pbo)
{
#if USE_PBO
	if(pbo->pbos)
	{
		glDeleteBuffers(pbo->num_pbos, pbo->pbos);
	
		free(pbo->pbos);
		pbo->num_pbos = 0;
		pbo->pbos = NULL;
	}

#endif
	if (pbo->pixels)
	{
		free(pbo->pixels);
		pbo->pixels = NULL;
	}

	pbo->num_downloads = 0;
	pbo->dx = 0;
	pbo->fmt = 0;
	pbo->nbytes = 0;
}

void PBO_Download(GrPBO* pbo)
{
	unsigned char* ptr;
	
#if USE_PBO
	if (pbo->num_downloads < pbo->num_pbos)
	{
		/*
		   First we need to make sure all our pbos are bound, so glMap/Unmap will
		   read from the oldest bound buffer first.
		*/
		glBindBuffer(GL_PIXEL_PACK_BUFFER, pbo->pbos[pbo->dx]);

#if defined(RENDERER_OGL)
		glGetTexImage(GL_TEXTURE_2D, 0, pbo->fmt, GL_UNSIGNED_BYTE, 0);
#else
		glReadPixels(0, 0, pbo->width, pbo->height, pbo->fmt, GL_UNSIGNED_BYTE, 0);   /* When a GL_PIXEL_PACK_BUFFER is bound, the last 0 is used as offset into the buffer to read into. */
#endif
	}
	else
	{
		/* Read from the oldest bound pbo */
		glBindBuffer(GL_PIXEL_PACK_BUFFER, pbo->pbos[pbo->dx]);

#if defined(RENDERER_OGL)
		ptr = (unsigned char*)glMapBuffer(GL_PIXEL_PACK_BUFFER, GL_READ_ONLY);
		if (NULL != ptr)
		{
			memcpy(pbo->pixels, ptr, pbo->nbytes);
			glUnmapBuffer(GL_PIXEL_PACK_BUFFER);
		}
		else
			eprintwarn("Failed to map the buffer\n");

		/* Trigger the next read. */
		glGetTexImage(GL_TEXTURE_2D, 0, pbo->fmt, GL_UNSIGNED_BYTE, 0);
#else
		glReadPixels(0, 0, pbo->width, pbo->height, GL_RGBA, GL_UNSIGNED_BYTE, pbo->pixels);
#endif
	}

	++pbo->dx;
	pbo->dx = pbo->dx % pbo->num_pbos;

	pbo->num_downloads++;

	if (pbo->num_downloads == UINT64_MAX)
		pbo->num_downloads = pbo->num_pbos;

	glBindBuffer(GL_PIXEL_PACK_BUFFER, 0);
#else
	// FIXME: THIS is very slow
	// Do not use at all

	// glBindBuffer(GL_PIXEL_PACK_BUFFER, 0); /* just make sure we're not accidentilly using a PBO. */
	// glGetTexImage(GL_TEXTURE_2D, 0, GL_RGBA, GL_UNSIGNED_BYTE, pbo->pixels);
#endif
}

GLuint		g_glVertexArray[2];
GLuint		g_glVertexBuffer[2];
int			g_curVertexBuffer = 0;

GLuint		g_glBlitFramebuffer;
GrPBO		g_glFramebufferPBO;

GLuint		g_glVRAMFramebuffer;

GLuint		g_glOffscreenFramebuffer;
GrPBO		g_glOffscreenPBO;

// GR_MoveScreenToVRAM: the last copy, until it is read back from the GPU
static GLuint	s_moveTexture = 0;
static GLuint	s_moveFramebuffer = 0;
static GLuint	s_moveBuffer = 0;
static RECT16	s_moveRect = { 0,0,0,0 };		// in VRAM
static int		s_movePending = 0;

#if USE_SCENE_FBO
static GLuint	s_sceneFramebuffer = 0;		// what the game draws to: the window of the other renderers
static GLuint	s_sceneTexture = 0;
static GLuint	s_sceneDepth = 0;
static GLuint	s_sceneStencil = 0;
static int		s_sceneWidth = 0;
static int		s_sceneHeight = 0;
static int		s_sceneScale = -1;			// TENCHU_RES: 0 = the screen's 4:3 area (default), N = N x the PSX display
static ShaderID	s_blitShader = 0;
static int		s_vertexAttribsSet = 0;		// GR_BindVertexBuffer has set the attributes (set again after a blit)

static void GR_EnsureSceneTarget();
static void GR_ScreenArea(float* x, float* w);
extern "C" int g_wideExtend = 0;		// widescreen (GR_UpdateWide): the extra PSX pixels on each side, rounded up
static float s_wideE = 0.0f;			// the same, exact
static void GR_SetVertexAttribs();
static void GR_BlitTexture(GLuint srcTex, int sx0, int sy0, int sx1, int sy1,
	GLuint dstFb, int dstW, int dstH, int dx0, int dy0, int dx1, int dy1, GLint filter);
#	define GR_SCREEN_FRAMEBUFFER	s_sceneFramebuffer
#	define SCENE_W					s_sceneWidth		// the size the game is drawn at
#	define SCENE_H					s_sceneHeight
#else
#	define GR_SCREEN_FRAMEBUFFER	0
#	define SCENE_W					g_windowWidth
#	define SCENE_H					g_windowHeight
#endif

#endif

#if defined(RENDERER_OGL) || defined(RENDERER_OGLES)
int GR_InitialiseGLContext(char* windowName, int fullscreen)
{
	int windowFlags = SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE;

#if defined(__ANDROID__)
	windowFlags |= SDL_WINDOW_FULLSCREEN;
#else
	if (fullscreen)
		windowFlags |= SDL_WINDOW_FULLSCREEN;
#endif

	if(g_windowWidth <= 0 || g_windowHeight <= 0)
		windowFlags |= SDL_WINDOW_FULLSCREEN_DESKTOP;

#if defined(RENDERER_OGLES)
	// Tenchu port: before the window, SDL chooses the EGL / GLX configuration with them
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, OGLES_VERSION);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
#endif

	g_window = SDL_CreateWindow(windowName, SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, g_windowWidth, g_windowHeight, windowFlags);

	if (g_window == NULL)
	{
		eprinterr("Failed to initialise SDL window!\n");
		return 0;
	}
	
#if defined(RENDERER_OGLES)

#if defined(__ANDROID__)
	//Override to full screen.
	SDL_DisplayMode displayMode;
	if (SDL_GetCurrentDisplayMode(0, &displayMode) == 0)
	{
		g_windowWidth = displayMode.w;		// Tenchu port: was screenWidth / windowWidth (did not compile)
		g_windowHeight = displayMode.h;
	}
#endif

	//SDL_GL_SetAttribute(SDL_GL_CONTEXT_EGL, 1);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, OGLES_VERSION);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);

	if(!SDL_GL_CreateContext(g_window))
	{
		eprinterr("Failed to initialise - OpenGL ES %d.x is not supported.\n", OGLES_VERSION);
		return 0;
	}

#elif defined(RENDERER_OGL)

	int major_version = 3;
	int minor_version = 3;
	int profile = SDL_GL_CONTEXT_PROFILE_CORE;

	// find best OpenGL version
	do
	{
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, major_version);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, minor_version);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, profile);

		if (SDL_GL_CreateContext(g_window))
			break;
	
		minor_version--;
		
	} while (minor_version >= 0);

	if (minor_version == -1)
	{
		eprinterr("Failed to initialise - OpenGL 3.x is not supported. Please update video drivers.\n");
		return 0;
	}
#endif

	return 1;
}
#endif

int GR_InitialiseGLExt()
{
#ifdef USE_GLAD
	GLenum err = gladLoadGL();

	if (err == 0)
		return 0;
#endif

#ifdef PSYX_GLES2_LOADER
	if (!PsyX_GLES2_Load())
		return 0;
#endif
	
	const char* rend = (const char*)glGetString(GL_RENDERER);
	const char* vendor = (const char*)glGetString(GL_VENDOR);
	eprintf("*Video adapter: %s by %s\n", rend, vendor);

	const char* versionStr = (const char*)glGetString(GL_VERSION);
	eprintf("*OpenGL version: %s\n", versionStr);

	const char* glslVersionStr = (const char*)glGetString(GL_SHADING_LANGUAGE_VERSION);
	eprintf("*GLSL version: %s\n", glslVersionStr);

#ifdef PSYX_GLES2_LOADER
	/* Tenchu port: ES 2.0 drivers need not have highp floats in fragment shaders (Mali-400/450). The
	   shaders then run at mediump (GR_Shader_Compile), which cannot address the 1024 texels of a VRAM
	   row exactly: textures from the right half of VRAM come out wrong. Logged to recognise it. */
	{
		static int s_logged = 0;
		GLint range[2] = { 0, 0 }, precision = 0;
		glGetShaderPrecisionFormat(GL_FRAGMENT_SHADER, GL_HIGH_FLOAT, range, &precision);
		if (!s_logged++)
		{
			if (precision == 0)
				eprintwarn("*GLSL ES: no highp float in fragment shaders, mediump is used: expect texture errors\n");
			else
				eprintf("*GLSL ES: fragment highp float, %d bits of precision\n", precision);
		}
	}
#endif

	return 1;
}

int GR_InitialiseRender(char* windowName, int width, int height, int fullscreen)
{
	g_windowWidth = width;
	g_windowHeight = height;

	// Due to debugging in fullscreen
	SDL_SetHint(SDL_HINT_ALLOW_TOPMOST, "0");
	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
#ifdef SDL_HINT_WINDOWS_DPI_AWARENESS
	SDL_SetHint(SDL_HINT_WINDOWS_DPI_AWARENESS, "permonitor");
#endif

#if USE_OPENGL
	SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 1);

#if defined(RENDERER_OGL) || defined(RENDERER_OGLES)
	if (!GR_InitialiseGLContext(windowName, fullscreen))
	{
		eprinterr("Failed to Initialise GL Context!\n");
		return 0;
	}
#endif

	if (!GR_InitialiseGLExt())
	{
		eprinterr("Failed to Intialise GL extensions\n");
		return 0;
	}
#endif
	
	return 1;
}

void GR_Shutdown()
{
#if USE_OPENGL
#if USE_VAO
	glDeleteVertexArrays(2, g_glVertexArray);
#endif
	glDeleteBuffers(2, g_glVertexBuffer);

#if USE_SCENE_FBO
	if (s_sceneFramebuffer)
	{
		glDeleteFramebuffers(1, &s_sceneFramebuffer);
		glDeleteTextures(1, &s_sceneTexture);
		if (s_sceneDepth) glDeleteRenderbuffers(1, &s_sceneDepth);
		if (s_sceneStencil) glDeleteRenderbuffers(1, &s_sceneStencil);
		s_sceneFramebuffer = 0;
	}
	if (s_blitShader)
		glDeleteProgram(s_blitShader);
#endif

	PBO_Destroy(&g_glFramebufferPBO);
	PBO_Destroy(&g_glOffscreenPBO);

	if (s_moveTexture)
	{
		glDeleteBuffers(1, &s_moveBuffer);
		glDeleteFramebuffers(1, &s_moveFramebuffer);
		glDeleteTextures(1, &s_moveTexture);
		s_moveTexture = 0;
	}

	s_movePending = 0;

	glDeleteFramebuffers(1, &g_glBlitFramebuffer);
	glDeleteFramebuffers(1, &g_glOffscreenFramebuffer);
	glDeleteFramebuffers(1, &g_glVRAMFramebuffer);

	GR_DestroyTexture(g_vramTexturesDouble[0]);
	GR_DestroyTexture(g_vramTexturesDouble[1]);

	GR_DestroyTexture(g_whiteTexture);
	GR_DestroyTexture(g_rgLutTexture);
	GR_DestroyTexture(g_fbTexture);
	GR_DestroyTexture(g_offscreenRTTexture);
#endif
}

void GR_UpdateSwapIntervalState(int swapInterval)
{
#if defined(RENDERER_OGL) || (OGLES_VERSION == 2 && !defined(__EMSCRIPTEN__))
	SDL_GL_SetSwapInterval(swapInterval);
#endif
}

void GR_BeginScene()
{
	g_lastBoundTexture = 0;

#if USE_OPENGL && USE_SCENE_FBO
	GR_EnsureSceneTarget();		// the window size may have changed
#endif

#if USE_OPENGL
#ifdef RENDERER_OGLES
	//glClearDepthf(1.0f);
#else
	glClearDepth(1.0f);
#endif
	/* the whole target: a clear honours the scissor (a clip left from the last frame would keep its old depth
	   outside it, hiding the native 3D and everything after it there) and the depth mask */
	glDisable(GL_SCISSOR_TEST);
	glDepthMask(GL_TRUE);
	glClear(GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
	if (g_PreviousScissorState)
		glEnable(GL_SCISSOR_TEST);
	g_PreviousDepthMode = -1;
#endif

	GR_UpdateVRAM();
	GR_SetViewPort(0, 0, SCENE_W, SCENE_H);

	if (g_dbg_wireframeMode)
	{
		GR_SetWireframe(1);

#if USE_OPENGL
		glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);
#endif
	}
}

void GR_EndScene()
{
	framebuffer_need_update = 1;
	
	if (g_dbg_wireframeMode)
		GR_SetWireframe(0);

#if USE_OPENGL && USE_VAO
	glBindVertexArray(0);
#endif
}

//----------------------------------------------------------------------------------------

unsigned short vram[VRAM_WIDTH * VRAM_HEIGHT];
static u_char rgLUT[LUT_WIDTH * LUT_HEIGHT * sizeof(u_int)];

void GR_ResetDevice()
{
	GR_UpdateSwapIntervalState(0);
}

typedef struct
{
	// shader itself
	ShaderID shader;

#if USE_OPENGL
	GLint projectionLoc;
	GLint projection3DLoc;
	GLint bilinearFilterLoc;
	GLint texelSizeLoc;
	GLint texLoc;
	GLint lutLoc;
	GLint ditherScaleLoc;	// Tenchu port: window pixels per PSX pixel (the dither cell is a PSX pixel)
#endif
} PSXGPU_Shader;

PSXGPU_Shader g_gpu_shader_4;
PSXGPU_Shader g_gpu_shader_8;
PSXGPU_Shader g_gpu_shader_16;
PSXGPU_Shader g_gpu_shader_32_rgba;

#if USE_OPENGL

GLint u_projectionLoc;
GLint u_projection3DLoc;
GLint u_texelSizeLoc;
GLint u_ditherScaleLoc = -1;

#if defined(RENDERER_OGLES) && (OGLES_VERSION == 2)
	/* Tenchu port (ES 2.0): the texel's byte is rounded before it is split into indices and the CLUT is
	   read at texel centres: an 8-bit luminance / alpha texel need not come back as exactly n / 255
	   (Mesa ES: dark holes in the 4-bit menu font where an index came out one too low) */
#define GPU_SAMPLE_TEXTURE_4BIT_FUNC\
    "   // returns 16 bit colour\n"\
    "   vec2 samplePSX(vec2 tc) {\n"\
    "       vec2 uv = (tc * vec2(0.25, 1.0) + v_page_clut.xy) * c_VRAMTexel;\n"\
    "       vec2 comp = VRAM(uv);\n"\
    "       float index = floor(fract(tc.x / 4.0 + 0.0001) * 4.0);\n"\
    "       float b = floor((index < 2.0 ? comp.x : comp.y) * 255.0 + 0.5);\n"\
    "       float hi = floor(b / 16.0 + 0.001);\n"\
    "       float nibble = mod(index, 2.0) < 0.5 ? b - hi * 16.0 : hi;\n"\
    "       vec2 clut_pos = v_page_clut.zw;\n"\
    "       clut_pos.x += (nibble + 0.5) * c_VRAMTexel.x;\n"\
    "       return VRAM(clut_pos);\n"\
    "   }\n"

#define GPU_SAMPLE_TEXTURE_8BIT_FUNC\
	"	// returns 16 bit colour\n"\
	"	vec2 samplePSX(vec2 tc) {\n"\
	"		vec2 uv = (tc * vec2(0.5, 1.0) + v_page_clut.xy) * c_VRAMTexel;\n"\
	"		vec2 comp = VRAM(uv);\n"\
	"		vec2 clut_pos = v_page_clut.zw;\n"\
	"		float b = floor((mod(tc.x, 2.0) < 1.0 ? comp.x : comp.y) * 255.0 + 0.5);\n"\
	"		clut_pos.x += (b + 0.5) * c_VRAMTexel.x;\n"\
	"		return VRAM(clut_pos);\n"\
	"	}\n"
#else
#define GPU_SAMPLE_TEXTURE_4BIT_FUNC\
    "   // returns 16 bit colour\n"\
    "   vec2 samplePSX(vec2 tc) {\n"\
    "       vec2 uv = (tc * vec2(0.25, 1.0) + v_page_clut.xy) * c_VRAMTexel;\n"\
    "       vec2 comp = VRAM(uv);\n"\
    "       int index = int(fract(tc.x / 4.0 + 0.0001) * 4.0);\n"\
    "       float v = _idx2(comp, index / 2) * (255.0 / 16.0);\n"\
    "       float f = floor(v + 0.001);\n"\
    "       vec2 c = vec2( (v - f) * 16.0, f );\n"\
    "       vec2 clut_pos = v_page_clut.zw;\n"\
    "       clut_pos.x += mix(c[0], c[1], mod(float(index), 2.0)) * c_VRAMTexel.x;\n"\
    "       return VRAM(clut_pos);\n"\
    "   }\n"

#define GPU_SAMPLE_TEXTURE_8BIT_FUNC\
	"	// returns 16 bit colour\n"\
	"	vec2 samplePSX(vec2 tc) {\n"\
	"		vec2 uv = (tc * vec2(0.5, 1.0) + v_page_clut.xy) * c_VRAMTexel;\n"\
	"		vec2 comp = VRAM(uv);\n"\
	"		vec2 clut_pos = v_page_clut.zw;\n"\
	"		int index = int(mod(tc.x, 2.0));\n"\
	"		clut_pos.x += _idx2(comp, index) * 255.0 * c_VRAMTexel.x;\n"\
	"		vec2 color_rg = VRAM(clut_pos);\n"\
	"		return VRAM(clut_pos);\n"\
	"	}\n"

#endif

#define GPU_SAMPLE_TEXTURE_16BIT_FUNC\
	"	vec2 samplePSX(vec2 tc) {\n"\
	"		vec2 uv = (tc + v_page_clut.xy) * c_VRAMTexel;\n"\
	"		vec2 color_rg = VRAM(uv);\n"\
	"		return color_rg;\n"\
	"	}\n"

#if (VRAM_FORMAT == GL_LUMINANCE_ALPHA)

#define GPU_FETCH_VRAM_FUNC \
		"	const vec2 c_VRAMTexel = vec2(1.0 / 1024.0, 1.0 / 512.0);\n"\
		"	uniform sampler2D s_texture;\n"\
		"	vec2 VRAM(vec2 uv) { return texture2D(s_texture, uv).ra; }\n"
#else

#define GPU_FETCH_VRAM_FUNC \
		"	const vec2 c_VRAMTexel = vec2(1.0 / 1024.0, 1.0 / 512.0);\n"\
		"	uniform sampler2D s_texture;\n"\
		"	vec2 VRAM(vec2 uv) { return texture2D(s_texture, uv).rg; }\n"
#endif

#if defined(RENDERER_OGL) || (OGLES_VERSION == 3)

#	define GPU_DITHERING \
		"	const mat4 c_dither = mat4(\n"\
		"		-4.0,  +0.0,  -3.0,  +1.0,\n"\
		"		+2.0,  -2.0,  +3.0,  -1.0,\n"\
		"		-3.0,  +1.0,  -4.0,  +0.0,\n"\
		"		+3.0,  -1.0,  +2.0,  -2.0) / 255.0;\n"\
		"	uniform vec2 u_ditherScale;\n"\
		"	vec4 dither(vec4 color) {\n"\
		"		ivec2 dc = ivec2(mod(floor(gl_FragCoord.xy / u_ditherScale), 4.0));\n"\
		"		color.xyz += vec3(c_dither[dc.x][dc.y] * v_texcoord.w);\n"\
		"		return color;\n"\
		"	}\n"

#	define GPU_ARRAY_FUNC\
		"	float _idx2(vec2 array, int idx) { return array[idx]; }\n"

#else

	// Tenchu port: GLSL ES 1.00 has no integer vectors indexing a matrix: the column is picked by
	// multiplying with a one-hot vector, the row with a dot product (same values as above)
#	define GPU_DITHERING \
		"	const mat4 c_dither = mat4(\n"\
		"		-4.0,  +0.0,  -3.0,  +1.0,\n"\
		"		+2.0,  -2.0,  +3.0,  -1.0,\n"\
		"		-3.0,  +1.0,  -4.0,  +0.0,\n"\
		"		+3.0,  -1.0,  +2.0,  -2.0) / 255.0;\n"\
		"	uniform vec2 u_ditherScale;\n"\
		"	vec4 dither(vec4 color) {\n"\
		"		vec2 dc = mod(floor(gl_FragCoord.xy / u_ditherScale), 4.0);\n"\
		"		const vec4 c_idx = vec4(0.0, 1.0, 2.0, 3.0);\n"\
		"		vec4 column = c_dither * vec4(equal(vec4(dc.x), c_idx));\n"\
		"		color.xyz += vec3(dot(column, vec4(equal(vec4(dc.y), c_idx))) * v_texcoord.w);\n"\
		"		return color;\n"\
		"	}\n"

#	define GPU_ARRAY_FUNC \
		"	float _idx2(vec2 array, int idx) { return idx == 0 ? array.x : array.y; }\n"

#endif

#define GPU_FRAGMENT_SAMPLE_SHADER(bit) \
	GPU_FETCH_VRAM_FUNC\
	GPU_ARRAY_FUNC\
	GPU_SAMPLE_TEXTURE_## bit ##BIT_FUNC\
	"	uniform sampler2D s_rgLut;\n"\
	"	const vec2 c_LUTTexel = vec2(1.0 / 256.0, 1.0 / 256.0);\n"\
	"	vec4 lut(vec2 rg) { return texture2D(s_rgLut, rg - c_LUTTexel * 0.0001); }\n"\
	"	vec4 bilinearTextureSample(vec2 P) {\n"\
	"		vec2 frac = fract(P);\n"\
	"		vec2 pixel = floor(P);\n"\
	"		vec2 C11 = samplePSX(pixel);\n"\
	"		vec2 C21 = samplePSX(pixel + vec2(1.0, 0.0));\n"\
	"		vec2 C12 = samplePSX(pixel + vec2(0.0, 1.0));\n"\
	"		vec2 C22 = samplePSX(pixel + vec2(1.0, 1.0));\n"\
	"		float ax1 = mix(float(C11.r + C11.g > 0.0), float(C21.r + C21.g > 0.0), frac.x);\n"\
	"		float ax2 = mix(float(C12.r + C12.g > 0.0), float(C22.r + C22.g > 0.0), frac.x);\n"\
	"		float axm = mix(ax1, ax2, frac.y);\n"\
	"		if(axm < 0.5) { discard; }\n"\
	"		vec4 x1 = mix(lut(C11), lut(C21), frac.x);\n"\
	"		vec4 x2 = mix(lut(C12), lut(C22), frac.x);\n"\
	"		vec4 t = mix(x1, x2, frac.y);\n"\
	"		t.w = 1.0 - t.w;\n"\
	"		return t;\n"\
	"	}\n"\
	"	vec4 nearestTextureSample(vec2 P) {\n"\
	"		vec2 rg = samplePSX(P);\n"\
	"		float rgm = rg.x + rg.y;\n"\
	"		if (rgm == 0.0) { discard; }\n"\
	"		vec4 t = lut(rg);\n"\
	"		t.w = 1.0 - t.w;\n"\
	"		return t;\n"\
	"	}\n"\
	"	uniform int bilinearFilter;\n"\
	"	void main() {\n"\
	"		vec4 color = (bilinearFilter > 0) ? bilinearTextureSample(v_texcoord.xy) : nearestTextureSample(v_texcoord.xy);\n"\
	"		fragColor = dither(color * v_color);\n"\
	"	}\n"
	
static const char* gpu_shader_common = R"(
	varying vec4 v_texcoord;
	varying vec4 v_color;
	varying vec4 v_page_clut;
	varying float v_z;
)";

const char* gpu_shader_4 = GPU_FRAGMENT_SAMPLE_SHADER(4);
const char* gpu_shader_8 = GPU_FRAGMENT_SAMPLE_SHADER(8);
const char* gpu_shader_16 = GPU_FRAGMENT_SAMPLE_SHADER(16);
const char* gpu_shader_32_rgba = 
	"	uniform sampler2D s_texture;\n"\
	"	uniform vec2 texelSize;\n"\
	"	void main() {\n"\
	"		vec2 tc = v_texcoord.xy * texelSize + texelSize * 0.5;\n"\
	"		vec4 color = texture2D(s_texture, tc);\n"\
	"		fragColor = dither(color * v_color);\n"\
	"	}\n";

#if USE_PGXP
#	define GTE_PERSPECTIVE_CORRECTION \
		"	mat4 ofsMat = mat4(\n"\
		"		vec4(1.0,  0.0,  0.0,  0.0),\n"\
		"		vec4(0.0,  1.0,  0.0,  0.0),\n"\
		"		vec4(0.0,  0.0,  1.0,  0.0),\n"\
		"		vec4(a_zw.z, -a_zw.w,  0.0,  1.0));\n"\
		"	vec2 geom_ofs = vec2(0.5, 0.5);\n"\
		"	vec4 fragPosition = (a_zw.y > 100.0 ? ofsMat * (Projection3D * vec4((a_position.xy + geom_ofs) * vec2(1.0,-1.0) * a_zw.y, a_zw.x, 1.0)) : (Projection * vec4(a_position.xy, 0.5, 1.0)));\n" \
		"	gl_Position = fragPosition;\n"
#else
	// Tenchu port: a_extra.zw moves the vertex by 1/16 pixels (seam expansion, PsyX_GPU.cpp); a_zw.xy is the
	// GTE's sub-pixel offset and a_zw.z its depth W (PGXP, PsyX_pgxp_cache.h): scaling the clip position by W
	// keeps the screen position and makes GL interpolate texture coordinates and colours perspective-correct.
	// W 0 (2D, HUD, TENCHU_PGXP=0): exactly the old affine path. Native 3D (PsyX_n3d.h): a_zw.w is the depth
	// (NDC) and W may be negative (behind the camera): the clip position is then still exact and GL clips it.
#	define GTE_PERSPECTIVE_CORRECTION \
		"	gl_Position = Projection * vec4(a_position.xy + a_extra.zw * 0.0625 + a_zw.xy, 0.0, 1.0);\n"\
		"	if (a_zw.z != 0.0) { gl_Position.z = a_zw.w; gl_Position *= a_zw.z; }\n"
#endif

#define GTE_VERTEX_SHADER \
	"	attribute vec4 a_position;\n"\
	"	attribute vec4 a_texcoord; // uv, color multiplier, dither\n"\
	"	attribute vec4 a_color;\n"\
	"	attribute vec4 a_extra; // texcoord.xy ofs, position.xy ofs (1/16 px)\n"\
	"	attribute vec4 a_zw;\n"\
	"	uniform mat4 Projection;\n"\
	"	uniform mat4 Projection3D;\n"\
	"	const vec2 c_UVFudge = vec2(0.00025, 0.00025);\n"\
	"	void main() {\n"\
	"		v_texcoord = a_texcoord;\n"\
	"		v_texcoord.xy += a_extra.xy * 0.5;\n"\
	"		v_color = a_color;\n"\
	"		v_color.xyz *= a_texcoord.z;\n"\
	"		v_page_clut.x = fract(a_position.z / 16.0) * 1024.0;\n"\
	"		v_page_clut.y = floor(a_position.z / 16.0) * 256.0;\n"\
	"		v_page_clut.z = fract(a_position.w / 64.0);\n"\
	"		v_page_clut.w = floor(a_position.w / 64.0) / 512.0;\n"\
	"		v_page_clut.xy += c_UVFudge;\n"\
	"		v_page_clut.zw += c_UVFudge;\n"\
	GTE_PERSPECTIVE_CORRECTION\
	"		v_z = (gl_Position.z - 40.0) * 0.005;\n"\
	"	}\n"

int GR_Shader_CheckShaderStatus(GLuint shader)
{
	char info[1024];
	GLint result;

	glGetShaderiv(shader, GL_COMPILE_STATUS, &result);

	if (result == GL_TRUE)
		return 1;
	
	glGetShaderInfoLog(shader, sizeof(info), NULL, info);
	if (info[0] && strlen(info) > 8)
	{
		eprinterr("%s\n", info);
		assert(0);
	}

	return 0;
}

int GR_Shader_CheckProgramStatus(GLuint program)
{
	char info[1024];
	GLint result;

	glGetProgramiv(program, GL_LINK_STATUS, &result);

	if (result == GL_TRUE)
		return 1;

	glGetProgramInfoLog(program, sizeof(info), NULL, info);
	if (info[0] && strlen(info) > 8)
	{
		eprinterr("%s\n", info);
		assert(0);
	}

	return 0;
}

ShaderID GR_Shader_Compile(const char* source, int isPsxShader)
{
#if defined(ES2_SHADERS)
	const char* GLSL_HEADER_VERT = R"(
		#version 100
		precision lowp  int;
		precision highp float;
	)";

	const char* GLSL_HEADER_FRAG = R"(
		#version 100
		#ifdef GL_FRAGMENT_PRECISION_HIGH
		precision highp int;
		precision highp float;
		#else
		precision mediump int;
		precision mediump float;
		#endif
		#define fragColor gl_FragColor
	)";
#elif defined(ES3_SHADERS)
	const char* GLSL_HEADER_VERT = R"(
		#version 300 es
		precision lowp  int;
		precision highp float;
		#define varying   out
		#define attribute in
		#define texture2D texture
	)";

	const char* GLSL_HEADER_FRAG = R"(
		#version 300 es
		precision lowp  int;
		precision highp float;
		#define varying     in
		#define texture2D   texture
		out vec4 fragColor;
	)";
#else
	const char* GLSL_HEADER_VERT = R"(
		#version 140
		precision lowp  int;
		precision highp float;
		#define varying   out
		#define attribute in
		#define texture2D texture
	)";

	const char* GLSL_HEADER_FRAG = R"(
		#version 140
		precision lowp  int;
		precision highp float;
		#define varying     in
		#define texture2D   texture
		out vec4 fragColor;
	)";
#endif

	char extra_vs_defines[1024];
	char extra_fs_defines[1024];
	extra_vs_defines[0] = 0;
	extra_fs_defines[0] = 0;

	strcat(extra_vs_defines, "#define VERTEX\n");
	strcat(extra_fs_defines, "#define FRAGMENT\n");
	if (g_cfg_bilinearFiltering)
	{
		strcat(extra_fs_defines, "#define BILINEAR_FILTER\n");
	}

	const char* vs_list_psx[] = { 
		GLSL_HEADER_VERT,
		extra_vs_defines,
		gpu_shader_common,
		GTE_VERTEX_SHADER
	};
	const char* fs_list_psx[] = {
		GLSL_HEADER_FRAG,
		extra_fs_defines,
		gpu_shader_common,
		GPU_DITHERING,
		source
	};

	const char* vs_list_src[] = { 
		GLSL_HEADER_VERT,
		extra_vs_defines,
		source,
	};
	const char* fs_list_src[] = {
		GLSL_HEADER_FRAG,
		extra_fs_defines,
		source
	};

	const char** vs_list = isPsxShader ? vs_list_psx : vs_list_src;
	const char** fs_list = isPsxShader ? fs_list_psx : fs_list_src;
	const int vs_list_cnt = isPsxShader ? 4 : 3;
	const int fs_list_cnt = isPsxShader ? 5 : 3;

	GLuint program = glCreateProgram();

	{
		GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
		glShaderSource(vertexShader, vs_list_cnt, vs_list, NULL);
		glCompileShader(vertexShader);

		if( GR_Shader_CheckShaderStatus(vertexShader) == 0 )
			eprinterr("Failed to compile Vertex Shader!\n");
	
		glAttachShader(program, vertexShader);
		glDeleteShader(vertexShader);
	}

	{
		GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
		glShaderSource(fragmentShader, fs_list_cnt, fs_list, NULL);
		glCompileShader(fragmentShader);

		if(GR_Shader_CheckShaderStatus(fragmentShader) == 0)
			eprinterr("Failed to compile Fragment Shader!\n");
	
		glAttachShader(program, fragmentShader);
		glDeleteShader(fragmentShader);
	}

	glBindAttribLocation(program, a_position, "a_position");
	glBindAttribLocation(program, a_texcoord, "a_texcoord");
	glBindAttribLocation(program, a_color, "a_color");
	glBindAttribLocation(program, a_extra, "a_extra");	// Tenchu port: GR_BindVertexBuffer feeds location a_extra

	glBindAttribLocation(program, a_zw, "a_zw");	// Tenchu port: PGXP offset/W without USE_PGXP too

	glLinkProgram(program);
	if(GR_Shader_CheckProgramStatus(program) == 0)
		eprinterr("Failed to link Shader!\n");

	GLint sampler = 0;
	glUseProgram(program);
	glUniform1iv(glGetUniformLocation(program, "s_rgLut"), 1, &sampler);
	glUniform1iv(glGetUniformLocation(program, "s_texture"), 1, &sampler);
	glUseProgram(0);

	return program;
}
#else
#error
#endif

//--------------------------------------------------------------------------------------------

void GR_GenerateCommonTextures()
{
	unsigned int whitePixelData = 0xFFFFFFFF;

#if USE_OPENGL
	glGenTextures(1, &g_whiteTexture);
	{
		glBindTexture(GL_TEXTURE_2D, g_whiteTexture);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, &whitePixelData);

		glBindTexture(GL_TEXTURE_2D, 0);
	}

	glGenTextures(1, &g_rgLutTexture);
	{
		glBindTexture(GL_TEXTURE_2D, g_rgLutTexture);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, LUT_WIDTH, LUT_HEIGHT, 0, GL_RGBA, GL_UNSIGNED_BYTE, &rgLUT);

		glBindTexture(GL_TEXTURE_2D, 0);
	}
#endif
}

TextureID GR_CreateRGBATexture(int width, int height, u_char* data /*= nullptr*/)
{
	TextureID newTexture;
	glGenTextures(1, &newTexture);

	glBindTexture(GL_TEXTURE_2D, newTexture);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, g_cfg_bilinearFiltering ? GL_LINEAR : GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, g_cfg_bilinearFiltering ? GL_LINEAR : GL_NEAREST);
	
	// another WebGL stuff. Texture will be black without clamp to edge
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
	glBindTexture(GL_TEXTURE_2D, 0);

	return newTexture;
}

void GR_CompilePSXShader(PSXGPU_Shader* sh, const char* source)
{
	sh->shader = GR_Shader_Compile(source, true);

#if USE_OPENGL
	sh->bilinearFilterLoc = glGetUniformLocation(sh->shader, "bilinearFilter");
	sh->projectionLoc = glGetUniformLocation(sh->shader, "Projection");
	sh->texelSizeLoc = glGetUniformLocation(sh->shader, "texelSize");
	sh->texLoc = glGetUniformLocation(sh->shader, "s_texture");
	sh->lutLoc = glGetUniformLocation(sh->shader, "s_rgLut");
	sh->ditherScaleLoc = glGetUniformLocation(sh->shader, "u_ditherScale");
#if USE_PGXP
	sh->projection3DLoc = glGetUniformLocation(sh->shader, "Projection3D");
#endif
#endif
}

void GR_InitialisePSXShaders()
{
	GR_CompilePSXShader(&g_gpu_shader_4, gpu_shader_4);
	GR_CompilePSXShader(&g_gpu_shader_8, gpu_shader_8);
	GR_CompilePSXShader(&g_gpu_shader_16, gpu_shader_16);
	GR_CompilePSXShader(&g_gpu_shader_32_rgba, gpu_shader_32_rgba);
}

void GR_InitRG8LUT()
{
	for (u_short y = 0; y < LUT_HEIGHT; y++)
	{
		u_char* row = rgLUT + y * (LUT_HEIGHT * 4);
		for (u_short x = 0; x < LUT_WIDTH; x++)
		{
			const u_short c = (y << 8) | x;
			u_char* pixel = row + x * 4;
			pixel[0] = (u_char)((c & 31)) << 3;
			pixel[1] = (u_char)((c >> 5) & 31) << 3;
			pixel[2] = (u_char)((c >> 10) & 31) << 3;
			pixel[3] = (u_char)((c >> 15) & 1) << 7;
		}
	}
}

static void GR_CreateDeviceObjects();

int GR_InitialisePSX()
{
	SDL_memset(vram, 0, VRAM_WIDTH * VRAM_HEIGHT * sizeof(unsigned short));
	GR_InitRG8LUT();
	GR_CreateDeviceObjects();
	GR_ResetDevice();

	return 1;
}

/* Tenchu port: every GL object and the GL state the renderer sets once; at start and when the GL
   context is new (GR_RestoreDevice) */
static void GR_CreateDeviceObjects()
{
	GR_GenerateCommonTextures();
	GR_InitialisePSXShaders();

#if USE_OPENGL
	glDepthFunc(GL_LEQUAL);
	glEnable(GL_STENCIL_TEST);
	glBlendColor(0.5f, 0.5f, 0.5f, 0.25f);

	// gen framebuffer
	{
		memset(&g_glFramebufferPBO, 0, sizeof(g_glFramebufferPBO));
		PBO_Init(&g_glFramebufferPBO, GL_RGBA, VRAM_WIDTH, VRAM_HEIGHT, 2);
		
		// make a special texture
		// it will be resized later
		glGenTextures(1, &g_fbTexture);
		{
			glBindTexture(GL_TEXTURE_2D, g_fbTexture);

			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);

			// default to VRAM size
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, VRAM_WIDTH, VRAM_HEIGHT, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);

			glBindTexture(GL_TEXTURE_2D, 0);
		}

		glGenFramebuffers(1, &g_glBlitFramebuffer);
		{
			glBindFramebuffer(GL_FRAMEBUFFER, g_glBlitFramebuffer);

			glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, g_fbTexture, 0);
			glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, 0, 0);
			glFramebufferTexture2D(GL_FRAMEBUFFER, GL_STENCIL_ATTACHMENT, GL_TEXTURE_2D, 0, 0);

			glBindFramebuffer(GL_FRAMEBUFFER, 0);
		}
	}

	// gen offscreen RT
	{
		memset(&g_glOffscreenPBO, 0, sizeof(g_glOffscreenPBO));
		PBO_Init(&g_glOffscreenPBO, GL_RGBA, VRAM_WIDTH, VRAM_HEIGHT, 2);
		
		// offscreen texture render target
		glGenTextures(1, &g_offscreenRTTexture);
		{
			glBindTexture(GL_TEXTURE_2D, g_offscreenRTTexture);

			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);

			// default to VRAM size
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, VRAM_WIDTH, VRAM_HEIGHT, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);

			glBindTexture(GL_TEXTURE_2D, 0);
		}

		glGenFramebuffers(1, &g_glOffscreenFramebuffer);
		{
			glBindFramebuffer(GL_FRAMEBUFFER, g_glOffscreenFramebuffer);

			glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, g_offscreenRTTexture, 0);
			glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, 0, 0);
			glFramebufferTexture2D(GL_FRAMEBUFFER, GL_STENCIL_ATTACHMENT, GL_TEXTURE_2D, 0, 0);

			glBindFramebuffer(GL_FRAMEBUFFER, 0);
		}
	}

	// gen VRAM textures.
	// double-buffered
	{
		int i;

		glGenTextures(2, g_vramTexturesDouble);

		for(i = 0; i < 2; i++)
		{
			glBindTexture(GL_TEXTURE_2D, g_vramTexturesDouble[i]);

			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);

			// set storage size
			glTexImage2D(GL_TEXTURE_2D, 0, VRAM_INTERNAL_FORMAT, VRAM_WIDTH, VRAM_HEIGHT, 0, VRAM_FORMAT, GL_UNSIGNED_BYTE, NULL);
		}

		g_vramTexture = g_vramTexturesDouble[0];

		glBindTexture(GL_TEXTURE_2D, 0);

		// VRAM framebuffer for offscreen blitting to VRAM
		glGenFramebuffers(1, &g_glVRAMFramebuffer);
		{
			glBindFramebuffer(GL_FRAMEBUFFER, g_glVRAMFramebuffer);

			glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, g_vramTexture, 0);
			glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, 0, 0);
			glFramebufferTexture2D(GL_FRAMEBUFFER, GL_STENCIL_ATTACHMENT, GL_TEXTURE_2D, 0, 0);

			glBindFramebuffer(GL_FRAMEBUFFER, 0);
		}
	}

	// gen vertex buffer and index buffer
	{
		int i;

		glGenBuffers(MAX_NUM_VERTEX_BUFFERS, g_glVertexBuffer);
#if USE_VAO
		glGenVertexArrays(MAX_NUM_VERTEX_BUFFERS, g_glVertexArray);
#endif

		for (i = 0; i < MAX_NUM_VERTEX_BUFFERS; i++)
		{
#if USE_VAO
			glBindVertexArray(g_glVertexArray[i]);
#endif

			glBindBuffer(GL_ARRAY_BUFFER, g_glVertexBuffer[i]);
			glBufferData(GL_ARRAY_BUFFER, sizeof(GrVertex) * MAX_VERTEX_BUFFER_SIZE, NULL, GL_DYNAMIC_DRAW);
		}

#if USE_VAO
		glBindVertexArray(0);
#endif
	}

#if USE_SCENE_FBO
	// the quad shader of GR_BlitTexture
	s_blitShader = GR_Shader_Compile(
		"	varying vec2 v_tc;\n"
		"#ifdef VERTEX\n"
		"	attribute vec4 a_position;\n"
		"	attribute vec4 a_texcoord;\n"
		"	void main() { v_tc = a_texcoord.xy; gl_Position = vec4(a_position.xy, 0.0, 1.0); }\n"
		"#else\n"
		"	uniform sampler2D s_texture;\n"
		"	void main() { gl_FragColor = texture2D(s_texture, v_tc); }\n"
		"#endif\n", 0);

	GR_EnsureSceneTarget();
#endif
#else
#error
#endif
}

/* Tenchu port: the GL context was lost and SDL made a new one (Android: SDL_RENDER_DEVICE_RESET after the
   app came back). The names of the old context mean nothing in the new one (and are not deleted: their
   context is gone); everything is created again, the state caches are set to the new context's
   defaults and VRAM is uploaded from its CPU copy. The scene drawn so far is lost (the next frame
   draws it again). */
int g_glGeneration = 0;		// counts the contexts: objects made on first use compare it (GR_ShowVRAM24)

void GR_RestoreDevice()
{
#if USE_OPENGL
	eprintwarn("GL context is new: recreating the GL objects\n");
	g_glGeneration++;

	g_vramTexturesDouble[0] = g_vramTexturesDouble[1] = 0;
	g_vramTexture = 0;
	g_vramTextureIdx = 0;
	g_rgLutTexture = 0;
	g_whiteTexture = 0;
	g_fbTexture = 0;
	g_offscreenRTTexture = 0;

	g_glVertexArray[0] = g_glVertexArray[1] = 0;
	g_glVertexBuffer[0] = g_glVertexBuffer[1] = 0;
	g_curVertexBuffer = 0;
	g_glBlitFramebuffer = 0;
	g_glOffscreenFramebuffer = 0;
	g_glVRAMFramebuffer = 0;

	GrPBO* pbos[2] = { &g_glFramebufferPBO, &g_glOffscreenPBO };
	for (int i = 0; i < 2; i++)
	{
		free(pbos[i]->pbos);
		free(pbos[i]->pixels);
		memset(pbos[i], 0, sizeof(GrPBO));
	}

	s_moveTexture = s_moveFramebuffer = s_moveBuffer = 0;
	s_moveRect.x = s_moveRect.y = s_moveRect.w = s_moveRect.h = 0;
	s_movePending = 0;

#if USE_SCENE_FBO
	s_sceneFramebuffer = s_sceneTexture = s_sceneDepth = s_sceneStencil = 0;
	s_sceneWidth = s_sceneHeight = 0;
	s_blitShader = 0;
	s_vertexAttribsSet = 0;
#endif

	// the state of a new context
	g_PreviousBlendMode = BM_NONE;
	g_PreviousDepthMode = 0;
	g_PreviousStencilMode = -1;		// unknown: set by the next GR_SetStencilMode
	g_PreviousScissorState = 0;
	g_PreviousOffscreenState = 0;
	g_PreviousFramebuffer.w = g_PreviousFramebuffer.h = 0;	// storage of g_fbTexture
	g_PreviousOffscreen.w = g_PreviousOffscreen.h = 0;
	g_PreviousShader = -1;
	g_lastBoundTexture = -1;
	framebuffer_need_update = 0;

	if (!GR_InitialiseGLExt())
		eprinterr("GL entry points missing in the new context\n");

	GR_CreateDeviceObjects();
	GR_ResetDevice();

	vram_need_update = 1;
	GR_UpdateVRAM();
	GR_SetViewPort(0, 0, SCENE_W, SCENE_H);
#endif
}

void GR_Ortho2D(float left, float right, float bottom, float top, float znear, float zfar)
{
	float a = 2.0f / (right - left);
	float b = 2.0f / (top - bottom);
	float c = 2.0f / (znear - zfar);

	float x = (left + right) / (left - right);
	float y = (bottom + top) / (bottom - top);

#if USE_OPENGL 
	// -1..1
	float z = (znear + zfar) / (znear - zfar);
#endif

	float ortho[16] = {
		a, 0, 0, 0,
		0, b, 0, 0,
		0, 0, c, 0,
		x, y, z, 1
	};

#if USE_OPENGL
	glUniformMatrix4fv(u_projectionLoc, 1, GL_FALSE, ortho);
#endif
}

void GR_Perspective3D(const float fov, const float width, const float height, const float zNear, const float zFar)
{
	float sinF, cosF;
	sinF = sinf(0.5f * fov);
	cosF = cosf(0.5f * fov);

	float h = cosF / sinF;
	float w = (h * height) / width;

	float persp[16] = {
		w, 0, 0, 0,
		0, h, 0, 0,
		0, 0, (zFar + zNear) / (zFar - zNear), 1,
		0, 0, -(2 * zFar * zNear) / (zFar - zNear), 0
	};

#if USE_OPENGL
	glUniformMatrix4fv(u_projection3DLoc, 1, GL_FALSE, persp);
#endif
}

void GR_SetupClipMode(const RECT16* rect, int enable)
{
	// [A] isinterlaced dirty hack for widescreen
	const bool scissorOn = enable && (activeDispEnv.isinter ||
		(	rect->x - activeDispEnv.disp.x > 0 ||
			rect->y - activeDispEnv.disp.y > 0 ||
			rect->w < activeDispEnv.disp.w - 1 ||
			rect->h < activeDispEnv.disp.h - 1));

	GR_SetScissorState(scissorOn);

	if (!scissorOn)
		return;

#if USE_PGXP
	const float emuScreenAspect = 1.0f / (PSX_SCREEN_ASPECT * (float)g_windowWidth / (float)g_windowHeight);
#else
	const float emuScreenAspect = 1.0f;
#endif

	const float psxScreenWInv = 1.0f / (float)activeDispEnv.disp.w;
	const float psxScreenHInv = 1.0f / (float)activeDispEnv.disp.h;

	// first map to 0..1
	float clipRectX = (float)(rect->x - activeDispEnv.disp.x) * psxScreenWInv;
	float clipRectY = (float)(rect->y - activeDispEnv.disp.y) * psxScreenHInv;
	float clipRectW = (float)(rect->w) * psxScreenWInv;
	float clipRectH = (float)(rect->h) * psxScreenHInv;

	// then map to screen
	{
		clipRectX -= 0.5f;

		clipRectX *= emuScreenAspect;
		clipRectW *= emuScreenAspect;

		clipRectX += 0.5f;
	}

#if USE_OPENGL
	// adjust scissor rectangle by the backbuffer size (window dimensions)
	const float flipOffset = SCENE_H - clipRectH * (float)SCENE_H;
	float areaX, areaW;		// widescreen: the display is the middle of the scene
	GR_ScreenArea(&areaX, &areaW);
	float crx = areaX + clipRectX * areaW;
	const float cry = clipRectY * (float)SCENE_H;
	float crw = clipRectW * areaW;
	// a drawing area as wide as the display is the whole screen: the widescreen sides too
	if (s_wideE > 0.0f && rect->x - activeDispEnv.disp.x <= 0 && rect->w >= activeDispEnv.disp.w - 1)
	{
		crx = 0.0f;
		crw = (float)SCENE_W;
	}
	const float crh = clipRectH * (float)SCENE_H;

	glScissor(crx, flipOffset - cry, crw, crh);
#endif
}

void PsyX_GetPSXWidescreenMappedViewport(struct _RECT16* rect)
{
#if USE_PGXP
	float psxScreenW, psxScreenH;
	float emuScreenAspect;

	emuScreenAspect = (float)(g_windowWidth) / (float)(g_windowHeight);

	psxScreenW = activeDispEnv.disp.w;
	psxScreenH = activeDispEnv.disp.h;

	rect->x = activeDispEnv.screen.x;
	rect->y = activeDispEnv.screen.y;

	rect->w = psxScreenW * emuScreenAspect * PSX_SCREEN_ASPECT; // windowWidth;
	rect->h = psxScreenH; // windowHeight;

	rect->x -= (rect->w - activeDispEnv.disp.w) / 2;

	rect->w += rect->x;
#else
	rect->x = activeDispEnv.screen.x;
	rect->y = activeDispEnv.screen.y;
	rect->w = activeDispEnv.disp.w;
	rect->h = activeDispEnv.disp.h;
#endif
}

void GR_SetShader(const ShaderID shader)
{
	if (g_PreviousShader != shader)
	{
#if USE_OPENGL
		glUseProgram(shader);
#else
#error
#endif

		g_PreviousShader = shader;
	}
}


void GR_SetTexture(TextureID texture, TexFormat texFormat)
{
	GLint texLoc = 0;
	GLint lutLoc = 0;
	GLint bilinearFilterLoc = 0;
	switch (texFormat)
	{
	case TF_4_BIT:
		GR_SetShader(g_gpu_shader_4.shader);
		bilinearFilterLoc = g_gpu_shader_4.bilinearFilterLoc;
		u_projectionLoc = g_gpu_shader_4.projectionLoc;
		u_projection3DLoc = g_gpu_shader_4.projection3DLoc;
		u_ditherScaleLoc = g_gpu_shader_4.ditherScaleLoc;
		texLoc = g_gpu_shader_4.texLoc;
		lutLoc = g_gpu_shader_4.lutLoc;
		u_texelSizeLoc = -1;
		break;
	case TF_8_BIT:
		GR_SetShader(g_gpu_shader_8.shader);
		bilinearFilterLoc = g_gpu_shader_8.bilinearFilterLoc;
		u_projectionLoc = g_gpu_shader_8.projectionLoc;
		u_projection3DLoc = g_gpu_shader_8.projection3DLoc;
		u_ditherScaleLoc = g_gpu_shader_8.ditherScaleLoc;
		texLoc = g_gpu_shader_8.texLoc;
		lutLoc = g_gpu_shader_8.lutLoc;
		u_texelSizeLoc = -1;
		break;
	case TF_16_BIT:
		GR_SetShader(g_gpu_shader_16.shader);
		bilinearFilterLoc = g_gpu_shader_16.bilinearFilterLoc;
		u_projectionLoc = g_gpu_shader_16.projectionLoc;
		u_projection3DLoc = g_gpu_shader_16.projection3DLoc;
		u_ditherScaleLoc = g_gpu_shader_16.ditherScaleLoc;
		texLoc = g_gpu_shader_16.texLoc;
		lutLoc = g_gpu_shader_16.lutLoc;
		u_texelSizeLoc = -1;
		break;
	case TF_32_BIT_RGBA:
		GR_SetShader(g_gpu_shader_32_rgba.shader);
		bilinearFilterLoc = -1;
		u_projectionLoc = g_gpu_shader_32_rgba.projectionLoc;
		u_projection3DLoc = g_gpu_shader_32_rgba.projection3DLoc;
		u_ditherScaleLoc = g_gpu_shader_32_rgba.ditherScaleLoc;
		texLoc = g_gpu_shader_32_rgba.texLoc;
		lutLoc = -1;
		u_texelSizeLoc = g_gpu_shader_32_rgba.texelSizeLoc;
		break;
	}

	if (g_dbg_texturelessMode) {
		texture = g_whiteTexture;
	}

#if USE_OPENGL
	// the uniforms belong to the shader: they are set also when only the shader has changed
	glUniform1i(texLoc, 0);
	glUniform1i(lutLoc, 1);

	if(bilinearFilterLoc != -1)
		glUniform1i(bilinearFilterLoc, g_cfg_bilinearFiltering);
#endif

	if (g_lastBoundTexture == texture) {
		return;
	}

#if USE_OPENGL
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, texture);

	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, g_rgLutTexture);

	glActiveTexture(GL_TEXTURE0);
#endif

	g_lastBoundTexture = texture;
}

void GR_SetOverrideTextureSize(int width, int height)
{
	if(u_texelSizeLoc == -1)
		return;

	// WebGL is fucking around with glUniform2f, so use vector version
	float vec[] = { 1.0f / (float)width, 1.0f / (float)height };
	glUniform2fv(u_texelSizeLoc, 1, vec);
}

void GR_DestroyTexture(TextureID texture)
{
	if (texture == -1)
		return;

#if USE_OPENGL
	glDeleteTextures(1, &texture);
#else
#error
#endif
}

// New data in all of the place of the last GR_MoveScreenToVRAM: the copy must not come over it later
static void DropScreenMove(int x, int y, int w, int h)
{
#if USE_OPENGL
	if (x <= s_moveRect.x && y <= s_moveRect.y &&
		x + w >= s_moveRect.x + s_moveRect.w && y + h >= s_moveRect.y + s_moveRect.h)
	{
		s_movePending = 0;
	}
#endif
}

void GR_ClearVRAM(int x, int y, int w, int h, unsigned char r, unsigned char g, unsigned char b)
{
	vram_need_update = 1;
	DropScreenMove(x, y, w, h);

	u_short* dst = vram + x + y * VRAM_WIDTH;

	if (x + w > VRAM_WIDTH)
		w = VRAM_WIDTH - x;

	if (y + h > VRAM_HEIGHT)
		h = VRAM_HEIGHT - y;

	// clear VRAM region with given color
	for (int i = 0; i < h; i++)
	{
		u_short* tmp = dst;

		for (int j = 0; j < w; j++)
			*tmp++ = r | (g << 5) | (b << 11);

		dst += VRAM_WIDTH;
	}
}

void GR_Clear(int x, int y, int w, int h, unsigned char r, unsigned char g, unsigned char b)
{
	framebuffer_need_update = 1;

#if USE_OPENGL
	glClearColor(r / 255.0f, g / 255.0f, b / 255.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
#endif
}

void GR_SaveVRAM(const char* outputFileName, int x, int y, int width, int height, int bReadFromFrameBuffer)
{
#if !defined(__EMSCRIPTEN__) && !defined(__ANDROID__)

#if USE_OPENGL

#define FLIP_Y (VRAM_HEIGHT - i - 1)

#endif

	FILE* fp = fopen(outputFileName, "wb");
	if (fp == NULL)
		return;

	unsigned char TGAheader[12] = { 0,0,2,0,0,0,0,0,0,0,0,0 };
	unsigned char header[6];
	header[0] = (width % 256);
	header[1] = (width / 256);
	header[2] = (height % 256);
	header[3] = (height / 256);
	header[4] = 16;
	header[5] = 0;

	fwrite(TGAheader, sizeof(unsigned char), 12, fp);
	fwrite(header, sizeof(unsigned char), 6, fp);

	for (int i = 0; i < VRAM_HEIGHT; i++)
	{
		fwrite(vram + VRAM_WIDTH * FLIP_Y, sizeof(short), VRAM_WIDTH, fp);
	}

	fclose(fp);

#undef FLIP_Y
#endif
}

#ifdef PSYX_GLES2_LOADER
/* Tenchu port: the OpenGL ES 2.0 entry points (PsyX_gles2.h) */
#define PSYX_GLES2_DEFINE(type, name) type psyx_##name = NULL;
PSYX_GLES2_FUNCTIONS(PSYX_GLES2_DEFINE)
#undef PSYX_GLES2_DEFINE

extern "C" int PsyX_GLES2_Load(void)
{
	int ok = 1;
#define PSYX_GLES2_LOAD(type, name) \
	psyx_##name = (type)SDL_GL_GetProcAddress(#name); \
	if (!psyx_##name) { eprinterr("OpenGL ES 2.0: no %s\n", #name); ok = 0; }
	PSYX_GLES2_FUNCTIONS(PSYX_GLES2_LOAD)
#undef PSYX_GLES2_LOAD
	return ok;
}
#endif

#if USE_OPENGL && USE_SCENE_FBO
/* Tenchu port: the size the game is drawn at. TENCHU_RES=native (default) or N: N x the PSX display
   (320x240 in the game), scaled to the window by GR_SwapWindow; TENCHU_RES=window: the window size.
   At 1x the polygons are sampled once per PSX pixel, as by the PSX GPU: at higher sizes the slivers
   between neighbouring map blocks (projected with different matrices, a PSX pixel apart) are drawn as
   continuous cracks that the PSX does not show (ISSUES.md 12). */
/* Tenchu port: widescreen. The PSX display (disp.w x disp.h, 4:3 on a TV) is drawn with s_wideE more PSX
   pixels on each side, so a wide screen shows more of the 3D world to the left and right; things placed in
   0..disp.w (HUD, text) stay where they were, in the middle, unstretched. Only while the game asks for it
   (PsyX_SetWidescreen: gameplay) and TENCHU_WIDE is not 0. The game's own culling reads g_wideExtend. */
static int s_wideWanted = 0;				// PsyX_SetWidescreen
static int s_wideAllowed = -1;				// TENCHU_WIDE: 0 off; 1 (default) the screen's shape
static float s_wideMaxAspect = 2.4f;		// 21.6:9, beyond it bars

extern "C" void PsyX_SetWidescreen(int on)
{
	s_wideWanted = on;
}

static int GR_DispW()
{
	const int dw = activeDispEnv.disp.w;
	return dw > 0 && dw <= VRAM_WIDTH ? dw : 320;
}

// the shape the picture is shown at: 4:3, or wider with the widescreen sides
static float GR_ViewAspect()
{
	return (4.0f / 3.0f) * (GR_DispW() + 2.0f * s_wideE) / (float)GR_DispW();
}

static void GR_UpdateWide(int screenW, int screenH)
{
	if (s_wideAllowed < 0)
	{
		const char* wide = getenv("TENCHU_WIDE");
		s_wideAllowed = !(wide && !strcmp(wide, "0"));
	}

	float e = 0.0f;
	if (s_wideAllowed && s_wideWanted && screenW > 0 && screenH > 0)
	{
		float aspect = (float)screenW / (float)screenH;
		if (aspect > s_wideMaxAspect)
			aspect = s_wideMaxAspect;
		if (aspect > 4.0f / 3.0f + 0.01f)
			e = GR_DispW() * 0.5f * (aspect / (4.0f / 3.0f) - 1.0f);
	}
	s_wideE = e;
	g_wideExtend = (int)ceilf(e);
}

// the widescreen sides (PSX pixels each), for the 2D quads that cover the display's whole width
extern "C" float PsyX_WideSides()
{
	return s_wideE;
}

// the PSX display's own part (0..disp.w) of the scene, in scene pixels
static void GR_ScreenArea(float* x, float* w)
{
	const float total = GR_DispW() + 2.0f * s_wideE;
	*x = (float)SCENE_W * s_wideE / total;
	*w = (float)SCENE_W * GR_DispW() / total;
}

/* Tenchu port: the largest rectangle of the picture's shape (GR_ViewAspect) inside w x h, centred */
static void GR_FitAspect(int w, int h, int* ow, int* oh)
{
	const float aspect = GR_ViewAspect();
	if ((float)w > (float)h * aspect) { *oh = h; *ow = (int)(h * aspect + 0.5f); }
	else { *ow = w; *oh = (int)(w / aspect + 0.5f); }
	if (*ow > w) *ow = w;
	if (*oh > h) *oh = h;
	if (*ow < 1) *ow = 1;
	if (*oh < 1) *oh = 1;
}

static void GR_SceneSize(int* w, int* h)
{
	if (s_sceneScale < 0)
	{
		// TENCHU_RES: unset / screen / native / window / 0 = the largest 4:3 area of the window (the screen's
		// own resolution, default); psx / 1 = the PSX display (320x240, the original look); 2..8 = N x that
		const char* res = getenv("TENCHU_RES");
		s_sceneScale = 0;
		if (res && !strcmp(res, "psx"))
			s_sceneScale = 1;
		else if (res && atoi(res) > 0)
			s_sceneScale = atoi(res) > 8 ? 8 : atoi(res);

		// TENCHU_SEAMFIX=0: no seam expansion. The expansion is in PSX pixels (7/16 of one), so it closes the
		// sub-pixel gaps between map blocks at any scene size; above 1x those gaps would otherwise be drawn as
		// continuous cracks (ISSUES.md 12)
		const char* fix = getenv("TENCHU_SEAMFIX");
		g_cfg_seamExpand = !(fix && !strcmp(fix, "0")) ? 7.0f / 16.0f : 0.0f;

		eprintinfo("TENCHU_RES: %s, seam expansion %s\n", s_sceneScale == 0 ? "screen (4:3 area of the window)" : "N x PSX display",
			g_cfg_seamExpand > 0.0f ? "on" : "off");
	}

	int ww = 0, wh = 0;
	if (g_window)
		SDL_GL_GetDrawableSize(g_window, &ww, &wh);
	if (ww <= 0 || wh <= 0) { ww = g_windowWidth; wh = g_windowHeight; }
	GR_UpdateWide(ww, wh);

	if (s_sceneScale == 0)
	{
		GR_FitAspect(ww, wh, w, h);
		return;
	}

	int dw = activeDispEnv.disp.w, dh = activeDispEnv.disp.h;
	if (dw <= 0 || dh <= 0 || dw > VRAM_WIDTH || dh > VRAM_HEIGHT)
	{
		dw = 320;
		dh = 240;
	}
	*w = (int)((dw + 2.0f * s_wideE) * s_sceneScale + 0.5f);
	*h = dh * s_sceneScale;
}

// (Re)creates the scene framebuffer (GR_SceneSize): RGBA8 texture, depth and stencil renderbuffers
static void GR_EnsureSceneTarget()
{
	int w = 0, h = 0;
	GR_SceneSize(&w, &h);

	// within the driver's limits (ES 2.0 promises little: a big window may exceed GL_MAX_TEXTURE_SIZE)
	static GLint s_maxSize = 0;
	if (s_maxSize <= 0)
	{
		GLint tex = 0, rb = 0, vp[2] = { 0, 0 };
		glGetIntegerv(GL_MAX_TEXTURE_SIZE, &tex);
		glGetIntegerv(GL_MAX_RENDERBUFFER_SIZE, &rb);
		glGetIntegerv(GL_MAX_VIEWPORT_DIMS, vp);
		s_maxSize = 1 << 14;
		if (tex > 0 && tex < s_maxSize) s_maxSize = tex;
		if (rb > 0 && rb < s_maxSize) s_maxSize = rb;
		if (vp[0] > 0 && vp[0] < s_maxSize) s_maxSize = vp[0];
		if (vp[1] > 0 && vp[1] < s_maxSize) s_maxSize = vp[1];
	}
	if (w > s_maxSize || h > s_maxSize)
	{
		const int big = w > h ? w : h;
		w = (int)((long long)w * s_maxSize / big);
		h = (int)((long long)h * s_maxSize / big);
	}

	if (w <= 0 || h <= 0 || (s_sceneFramebuffer && w == s_sceneWidth && h == s_sceneHeight))
		return;

	static int packedDepthStencil = -1;

	if (packedDepthStencil < 0)
	{
		const char* ext = (const char*)glGetString(GL_EXTENSIONS);
		packedDepthStencil = ext && strstr(ext, "GL_OES_packed_depth_stencil") != NULL;
	}

	if (!s_sceneFramebuffer)
	{
		glGenFramebuffers(1, &s_sceneFramebuffer);
		glGenTextures(1, &s_sceneTexture);
		glGenRenderbuffers(1, &s_sceneDepth);
		if (!packedDepthStencil)
			glGenRenderbuffers(1, &s_sceneStencil);
	}

	s_sceneWidth = w;
	s_sceneHeight = h;

	glBindTexture(GL_TEXTURE_2D, s_sceneTexture);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);	// no mipmaps (NPOT)
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
	glBindTexture(GL_TEXTURE_2D, g_lastBoundTexture == (TextureID)-1 ? 0 : g_lastBoundTexture);

	glBindFramebuffer(GL_FRAMEBUFFER, s_sceneFramebuffer);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, s_sceneTexture, 0);

	// depth and stencil: one packed 24/8 buffer (OES_packed_depth_stencil), else separate 16 + 8 bit ones
	// (core ES 2.0); drivers that take no separate buffers get only the stencil (the mask bit; without
	// PGXP all depths are equal) or at last only the depth
	GLenum status = GL_FRAMEBUFFER_UNSUPPORTED;
	const char* kind = "none";

	if (packedDepthStencil)
	{
		glBindRenderbuffer(GL_RENDERBUFFER, s_sceneDepth);
		glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8_OES, w, h);
		glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, s_sceneDepth);
		glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_STENCIL_ATTACHMENT, GL_RENDERBUFFER, s_sceneDepth);
		status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
		kind = "depth24 stencil8";
	}

	if (status != GL_FRAMEBUFFER_COMPLETE)
	{
		if (!s_sceneStencil)
			glGenRenderbuffers(1, &s_sceneStencil);
		glBindRenderbuffer(GL_RENDERBUFFER, s_sceneDepth);
		glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT16, w, h);
		glBindRenderbuffer(GL_RENDERBUFFER, s_sceneStencil);
		glRenderbufferStorage(GL_RENDERBUFFER, GL_STENCIL_INDEX8, w, h);
		glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, s_sceneDepth);
		glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_STENCIL_ATTACHMENT, GL_RENDERBUFFER, s_sceneStencil);
		status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
		kind = "depth16 + stencil8";
	}

	if (status != GL_FRAMEBUFFER_COMPLETE)
	{
		glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, 0);
		status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
		kind = "stencil8, no depth";
	}

	if (status != GL_FRAMEBUFFER_COMPLETE)
	{
		glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_STENCIL_ATTACHMENT, GL_RENDERBUFFER, 0);
		glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, s_sceneDepth);
		status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
		kind = "depth16, no stencil";
	}
	glBindRenderbuffer(GL_RENDERBUFFER, 0);

	if (status != GL_FRAMEBUFFER_COMPLETE)
	{
		eprinterr("scene framebuffer %dx%d incomplete (0x%x)\n", w, h, status);
	}
	else
	{
		eprintinfo("scene framebuffer %dx%d (%s)\n", w, h, kind);
	}

	glDisable(GL_SCISSOR_TEST);
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	glClearDepthf(1.0f);
	glClearStencil(0);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
	if (g_PreviousScissorState)
		glEnable(GL_SCISSOR_TEST);

	glBindFramebuffer(GL_FRAMEBUFFER, g_PreviousOffscreenState ? g_glOffscreenFramebuffer : s_sceneFramebuffer);
}

/* The glBlitFramebuffer of OpenGL ES 2.0: draws the rectangle sx0,sy0 - sx1,sy1 (texels, GL rows: 0 is
   the first row of the texture) of srcTex to dx0,dy0 - dx1,dy1 of the framebuffer dstFb (dstW x dstH).
   Reversed coordinates flip, as with glBlitFramebuffer. Scissor, blending, depth and stencil are off for
   it; all the state the renderer keeps is restored. */
static void GR_BlitTexture(GLuint srcTex, int sx0, int sy0, int sx1, int sy1,
	GLuint dstFb, int dstW, int dstH, int dx0, int dy0, int dx1, int dy1, GLint filter)
{
	GLint texW = 0, texH = 0;		// ES 2.0 can't ask a texture its size: the callers' textures are known
	if (srcTex == s_sceneTexture) { texW = s_sceneWidth; texH = s_sceneHeight; }
	else { texW = sx0 > sx1 ? sx0 : sx1; texH = sy0 > sy1 ? sy0 : sy1; }	// the whole texture

	GLint prevFb = 0, prevBuffer = 0, viewport[4];
	glGetIntegerv(GL_FRAMEBUFFER_BINDING, &prevFb);
	glGetIntegerv(GL_ARRAY_BUFFER_BINDING, &prevBuffer);
	glGetIntegerv(GL_VIEWPORT, viewport);

	const GLboolean scissor = glIsEnabled(GL_SCISSOR_TEST);
	const GLboolean blend = glIsEnabled(GL_BLEND);
	const GLboolean depth = glIsEnabled(GL_DEPTH_TEST);
	const GLboolean stencil = glIsEnabled(GL_STENCIL_TEST);
	glDisable(GL_SCISSOR_TEST);
	glDisable(GL_BLEND);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_STENCIL_TEST);

	glBindFramebuffer(GL_FRAMEBUFFER, dstFb);
	glViewport(0, 0, dstW, dstH);
	glUseProgram(s_blitShader);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, srcTex);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filter);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filter);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

	const float x0 = dx0 * 2.0f / dstW - 1.0f, x1 = dx1 * 2.0f / dstW - 1.0f;
	const float y0 = dy0 * 2.0f / dstH - 1.0f, y1 = dy1 * 2.0f / dstH - 1.0f;
	const float u0 = (float)sx0 / texW, u1 = (float)sx1 / texW;
	const float v0 = (float)sy0 / texH, v1 = (float)sy1 / texH;
	const float quad[16] = {
		x0, y0, u0, v0,
		x1, y0, u1, v0,
		x0, y1, u0, v1,
		x1, y1, u1, v1,
	};

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	for (int i = a_position; i <= a_extra; i++)
		glDisableVertexAttribArray(i);
	glEnableVertexAttribArray(a_position);
	glEnableVertexAttribArray(a_texcoord);
	glVertexAttribPointer(a_position, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), quad);
	glVertexAttribPointer(a_texcoord, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), quad + 2);
	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
	glDisableVertexAttribArray(a_position);
	glDisableVertexAttribArray(a_texcoord);

	// restore
	glBindBuffer(GL_ARRAY_BUFFER, prevBuffer);
	if (s_vertexAttribsSet && prevBuffer)
		GR_SetVertexAttribs();

	glBindTexture(GL_TEXTURE_2D, g_lastBoundTexture == (TextureID)-1 ? 0 : g_lastBoundTexture);
	glUseProgram(g_PreviousShader == (ShaderID)-1 ? 0 : g_PreviousShader);
	glBindFramebuffer(GL_FRAMEBUFFER, prevFb);
	glViewport(viewport[0], viewport[1], viewport[2], viewport[3]);

	if (scissor) glEnable(GL_SCISSOR_TEST);
	if (blend) glEnable(GL_BLEND);
	if (depth) glEnable(GL_DEPTH_TEST);
	if (stencil) glEnable(GL_STENCIL_TEST);
}

// glReadPixels of the bound framebuffer, w x h RGBA (ES 2.0 reads only GL_RGBA / GL_UNSIGNED_BYTE for sure)
static u_char* GR_ReadPixelsRGBA(GLuint fb, int x, int y, int w, int h)
{
	static u_char* s_pixels = NULL;
	static size_t s_size = 0;
	const size_t size = (size_t)w * h * 4;

	if (size > s_size)
	{
		free(s_pixels);
		s_pixels = (u_char*)malloc(size);
		s_size = size;
	}

	GLint prevFb = 0;
	glGetIntegerv(GL_FRAMEBUFFER_BINDING, &prevFb);
	glBindFramebuffer(GL_FRAMEBUFFER, fb);
	glPixelStorei(GL_PACK_ALIGNMENT, 4);
	glReadPixels(x, y, w, h, GL_RGBA, GL_UNSIGNED_BYTE, s_pixels);
	glBindFramebuffer(GL_FRAMEBUFFER, prevFb);

	return s_pixels;
}
#endif

void GR_CopyRGBAFramebufferToVRAM(u_int* src, int x, int y, int w, int h, int update_vram, int flip_y)
{
	assert(x >= 0);
	assert(y >= 0);
	assert(x + w <= VRAM_WIDTH);
	assert(y + h <= VRAM_WIDTH);

	ushort* fb = (ushort*)malloc(w * h * sizeof(ushort));
	uint* data_src = (uint*)src;
	ushort* data_dst = (ushort*)fb;

	for (int i = 0; i < h; i++)
	{
		for (int j = 0; j < w; j++)
		{
			uint c = *data_src++;

			u_char b = ((c >> 3) & 0x1F);
			u_char g = ((c >> 11) & 0x1F);
			u_char r = ((c >> 19) & 0x1F);
			//u_char a = ((c >> 24) & 0x1F);

			int a = r == g == b == 0 ? 0 : 1;

			*data_dst++ = r | (g << 5) | (b << 10) | (a << 15);
		}
	}

	ushort* ptr = (ushort*)vram + VRAM_WIDTH * y + x;

	for (int fy = 0; fy < h; fy++)
	{
		int py = flip_y ? (h - fy - 1) : fy;
		ushort* fb_ptr = fb + (h * py / h) * w;

		for (int fx = 0; fx < w; fx++)
			ptr[fx] = fb_ptr[w * fx / w];

		ptr += VRAM_WIDTH;
	}

	free(fb);

	if (update_vram)
		vram_need_update = 1;
}

void GR_ReadFramebufferDataToVRAM()
{
	int x, y, w, h;
	if (!framebuffer_need_update)
		return;

	framebuffer_need_update = 0;

	x = g_PreviousFramebuffer.x;
	y = g_PreviousFramebuffer.y;
	w = g_PreviousFramebuffer.w;
	h = g_PreviousFramebuffer.h;

#if USE_OPENGL && USE_FRAMEBUFFER_BLIT
	/* Tenchu port: read the stored screen (g_fbTexture in g_glBlitFramebuffer, w x h, top row first)
	   straight back as RGBA. The PBO path read whatever framebuffer was bound, returned the previous
	   read's pixels, ignored the row stride and decoded RGBA as BGRA (red and blue swapped on every
	   read-back: the paused frame alternated orange / blue). */
	if (w <= 0 || h <= 0 || x + w > VRAM_WIDTH || y + h > VRAM_HEIGHT)
		return;

	static u_int s_pixels[VRAM_WIDTH * VRAM_HEIGHT];

	glBindFramebuffer(GL_READ_FRAMEBUFFER, g_glBlitFramebuffer);
#ifdef GL_PIXEL_PACK_BUFFER
	glBindBuffer(GL_PIXEL_PACK_BUFFER, 0);
#endif
	glPixelStorei(GL_PACK_ALIGNMENT, 4);
	glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, s_pixels);
	glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);

	for (int i = 0; i < h; i++)
	{
		const u_char* src = (const u_char*)(s_pixels + i * w);
		ushort* dst = (ushort*)vram + VRAM_WIDTH * (y + i) + x;

		for (int j = 0; j < w; j++, src += 4)
		{
			const int r = src[0] >> 3, g = src[1] >> 3, b = src[2] >> 3;
			dst[j] = (ushort)(r | (g << 5) | (b << 10) | ((r | g | b) ? 0x8000 : 0));
		}
	}
#elif USE_OPENGL && USE_SCENE_FBO
	/* Tenchu port (ES 2.0): the same, g_fbTexture (w x h, top row first) read with glReadPixels */
	if (w <= 0 || h <= 0 || x + w > VRAM_WIDTH || y + h > VRAM_HEIGHT)
		return;

	const u_char* pixels = GR_ReadPixelsRGBA(g_glBlitFramebuffer, 0, 0, w, h);

	for (int i = 0; i < h; i++)
	{
		const u_char* src = pixels + i * w * 4;
		ushort* dst = (ushort*)vram + VRAM_WIDTH * (y + i) + x;

		for (int j = 0; j < w; j++, src += 4)
		{
			const int r = src[0] >> 3, g = src[1] >> 3, b = src[2] >> 3;
			dst[j] = (ushort)(r | (g << 5) | (b << 10) | ((r | g | b) ? 0x8000 : 0));
		}
	}

	// no framebuffer blit wrote the screen into the VRAM texture: it is uploaded again
	vram_need_update = 1;
#endif
}

void GR_SetScissorState(int enable)
{
	if (g_PreviousScissorState == enable)
		return;

#if USE_OPENGL
	if (g_PreviousScissorState)
		glDisable(GL_SCISSOR_TEST);
	else
		glEnable(GL_SCISSOR_TEST);
#endif
	g_PreviousScissorState = enable;
}

// Tenchu port: the PSX dithers per VRAM pixel; the window has scale x scale pixels for each
static void GR_SetDitherScale(float sx, float sy)
{
#if USE_OPENGL
	if (u_ditherScaleLoc == -1)
		return;

	const float vec[] = { sx > 1.0f ? sx : 1.0f, sy > 1.0f ? sy : 1.0f };
	glUniform2fv(u_ditherScaleLoc, 1, vec);
#endif
}

void GR_SetOffscreenState(const RECT16* offscreenRect, int enable)
{
	if (enable)
		GR_SetDitherScale(1.0f, 1.0f);		// the offscreen target is in PSX pixels
	else if (activeDispEnv.disp.w > 0 && activeDispEnv.disp.h > 0)
		GR_SetDitherScale((float)SCENE_W / (activeDispEnv.disp.w + 2.0f * s_wideE), (float)SCENE_H / activeDispEnv.disp.h);

	if (enable)
	{
		// setup render target viewport
#if USE_PGXP
		GR_Ortho2D(-0.5f, 0.5f, 0.5f, -0.5f, -1.0f, 1.0f);
#else
		GR_Ortho2D(0, offscreenRect->w, offscreenRect->h, 0, -1.0f, 1.0f);
#endif
	}
	else
	{
		// setup default viewport
#if USE_PGXP

		// these constants below are guessed
		const float perspectiveFOV = 0.9265f;
		const float perspectiveZNear = 0.25f;
		const float perspectiveZFar = 1000.0f;

		const float emuScreenAspect = (float)(g_windowWidth) / (float)(g_windowHeight);

		GR_Ortho2D(-0.5f * emuScreenAspect * PSX_SCREEN_ASPECT, 0.5f * emuScreenAspect * PSX_SCREEN_ASPECT, 0.5f, -0.5f, -1.0f, 1.0f);
		GR_Perspective3D(perspectiveFOV, 1.0f, 1.0f / (emuScreenAspect * PSX_SCREEN_ASPECT), perspectiveZNear, perspectiveZFar);
#else
		GR_Ortho2D(-s_wideE, activeDispEnv.disp.w + s_wideE, activeDispEnv.disp.h, 0, -1.0f, 1.0f);
#endif
	}

	if (g_PreviousOffscreenState == enable)
		return;

	g_PreviousOffscreenState = enable;

#if USE_OPENGL
	if (enable)
	{
		// set storage size first
		if (g_PreviousOffscreen.w != offscreenRect->w ||
			g_PreviousOffscreen.h != offscreenRect->h)		// Tenchu port: was &&
		{
			glBindTexture(GL_TEXTURE_2D, g_offscreenRTTexture);
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, offscreenRect->w, offscreenRect->h, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
			glBindTexture(GL_TEXTURE_2D, 0);
		}

		g_PreviousOffscreen = *offscreenRect;

		GR_SetViewPort(0, 0, offscreenRect->w, offscreenRect->h);
		glBindFramebuffer(GL_FRAMEBUFFER, g_glOffscreenFramebuffer);

		// clear it out
		glClearColor(0.5f, 0.5f, 0.5f, 0.0f);
		glClear(GL_COLOR_BUFFER_BIT);
	}
	else
	{
		GR_SetViewPort(0, 0, SCENE_W, SCENE_H);

#if USE_OFFSCREEN_BLIT
		// before drawing set source and target
		{
			glBindFramebuffer(GL_FRAMEBUFFER, g_glVRAMFramebuffer);

			// rebind texture
			glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, g_vramTexture, 0);

			// setup draw and read framebuffers
			glBindFramebuffer(GL_READ_FRAMEBUFFER, g_glOffscreenFramebuffer);					// source is backbuffer
			glBindFramebuffer(GL_DRAW_FRAMEBUFFER, g_glVRAMFramebuffer);

			glBlitFramebuffer(0, 0, g_PreviousOffscreen.w, g_PreviousOffscreen.h, 
								g_PreviousOffscreen.x, g_PreviousOffscreen.y + g_PreviousOffscreen.h, g_PreviousOffscreen.x + g_PreviousOffscreen.w, g_PreviousOffscreen.y,
								GL_COLOR_BUFFER_BIT, GL_NEAREST);

			// done, unbind
			glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);
			glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
		}
#endif
		
#if USE_SCENE_FBO
		/* Tenchu port (ES 2.0): read the offscreen target back (bottom row first) into VRAM */
		{
			static int s_logged = 0;
			if (!s_logged++) eprintinfo("ES2: first offscreen read-back %dx%d\n", g_PreviousOffscreen.w, g_PreviousOffscreen.h);
			const int ow = g_PreviousOffscreen.w, oh = g_PreviousOffscreen.h;
			const u_char* pixels = GR_ReadPixelsRGBA(g_glOffscreenFramebuffer, 0, 0, ow, oh);

			for (int i = 0; i < oh; i++)
			{
				const int vy = g_PreviousOffscreen.y + oh - 1 - i;
				if (vy < 0 || vy >= VRAM_HEIGHT)
					continue;

				const u_char* src = pixels + i * ow * 4;
				ushort* dst = vram + VRAM_WIDTH * vy;

				for (int j = 0; j < ow; j++, src += 4)
				{
					const int vx = g_PreviousOffscreen.x + j;
					if (vx < 0 || vx >= VRAM_WIDTH)
						continue;

					const int r = src[0] >> 3, g = src[1] >> 3, b = src[2] >> 3;
					dst[vx] = (ushort)(r | (g << 5) | (b << 10) | ((r | g | b) ? 0x8000 : 0));
				}
			}

			vram_need_update = 1;
		}
		glBindFramebuffer(GL_FRAMEBUFFER, GR_SCREEN_FRAMEBUFFER);
#else
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
		// copy rendering results to VRAM texture
		{
			// reat the texture
			glBindTexture(GL_TEXTURE_2D, g_offscreenRTTexture);
			//glGetTexImage(GL_TEXTURE_2D, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
			PBO_Download(&g_glOffscreenPBO);
			glBindTexture(GL_TEXTURE_2D, g_lastBoundTexture);

			// Don't forcely update VRAM
			GR_CopyRGBAFramebufferToVRAM((u_int*)g_glOffscreenPBO.pixels, 
				g_PreviousOffscreen.x, g_PreviousOffscreen.y, g_PreviousOffscreen.w, g_PreviousOffscreen.h, 
				USE_OFFSCREEN_BLIT == 0, 1);
		}
#endif

	}
#endif
}

void GR_StoreFrameBuffer(int x, int y, int w, int h)
{
#if USE_OPENGL
	// set storage size first
	if (g_PreviousFramebuffer.w != w ||
		g_PreviousFramebuffer.h != h)
	{
		glBindTexture(GL_TEXTURE_2D, g_fbTexture);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
		glBindTexture(GL_TEXTURE_2D, 0);
	}

	g_PreviousFramebuffer.x = x;
	g_PreviousFramebuffer.y = y;
	g_PreviousFramebuffer.w = w;
	g_PreviousFramebuffer.h = h;

#if USE_FRAMEBUFFER_BLIT
	glBindFramebuffer(GL_FRAMEBUFFER, g_glBlitFramebuffer);

	// before drawing set source and target
	{
		// setup draw and read framebuffers
		glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);					// source is backbuffer
		glBindFramebuffer(GL_DRAW_FRAMEBUFFER, g_glBlitFramebuffer);

		// the texture has only the screen, not all of VRAM
		glBlitFramebuffer(0, 0, g_windowWidth, g_windowHeight, 0, h, w, 0, GL_COLOR_BUFFER_BIT, GL_NEAREST);

		// Blit framebuffer to VRAM screen area

		// before drawing set source and target
		glBindFramebuffer(GL_FRAMEBUFFER, g_glVRAMFramebuffer);

		// rebind vram texture
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, g_vramTexture, 0);

		// setup draw and read framebuffers
		glBindFramebuffer(GL_READ_FRAMEBUFFER, g_glBlitFramebuffer);					// source is backbuffer
		glBindFramebuffer(GL_DRAW_FRAMEBUFFER, g_glVRAMFramebuffer);

		glBlitFramebuffer(0, 0, w, h,
			x, y + h, x + w, y,
			GL_COLOR_BUFFER_BIT, GL_NEAREST);

		
		// done, unbind
		glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);
		glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
	}

	// after drawing
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	glFlush();
#else
	// Tenchu port (ES 2.0): the scene, scaled to w x h, top row first (as the blit above)
	{
		float ax, aw;		// widescreen: only the display's own part
		GR_ScreenArea(&ax, &aw);
		GR_BlitTexture(s_sceneTexture, (int)(ax + 0.5f), 0, (int)(ax + aw + 0.5f), s_sceneHeight,
			g_glBlitFramebuffer, w, h, 0, h, w, 0, GL_NEAREST);
	}
#endif

	GR_ReadFramebufferDataToVRAM();
#endif
}

// Puts the last GR_MoveScreenToVRAM to VRAM; waits for the GPU if it has not drawn that far
static void FinishScreenMove()
{
#if USE_OPENGL && USE_FRAMEBUFFER_BLIT
	if (!s_movePending)
		return;

	s_movePending = 0;

	const int w = s_moveRect.w;
	const int h = s_moveRect.h;

	glBindBuffer(GL_PIXEL_PACK_BUFFER, s_moveBuffer);

	const u_char* src = (const u_char*)glMapBufferRange(GL_PIXEL_PACK_BUFFER, 0, w * h * 4, GL_MAP_READ_BIT);

	if (src)
	{
		for (int i = 0; i < h; i++)
		{
			u_short* dst = vram + (s_moveRect.y + i) * VRAM_WIDTH + s_moveRect.x;

			for (int j = 0; j < w; j++, src += 4)
				*dst++ = (src[0] >> 3) | ((src[1] >> 3) << 5) | ((src[2] >> 3) << 10);
		}

		glUnmapBuffer(GL_PIXEL_PACK_BUFFER);
		vram_need_update = 1;
	}
	else
		eprintwarn("Failed to map the buffer\n");

	glBindBuffer(GL_PIXEL_PACK_BUFFER, 0);
#endif
}

void GR_MoveScreenToVRAM(const RECT16* rect, const RECT16* screen, int dst_x, int dst_y)
{
#if USE_OPENGL && USE_FRAMEBUFFER_BLIT
	const int w = rect->w;
	const int h = rect->h;

	if (w <= 0 || h <= 0 || dst_x < 0 || dst_y < 0 || dst_x + w > VRAM_WIDTH || dst_y + h > VRAM_HEIGHT)
		return;

	// there is room for one copy; one to the same place replaces it
	DropScreenMove(dst_x, dst_y, w, h);
	FinishScreenMove();

	if (!s_moveTexture)
	{
		glGenTextures(1, &s_moveTexture);
		glGenFramebuffers(1, &s_moveFramebuffer);
		glGenBuffers(1, &s_moveBuffer);
		s_moveRect.w = s_moveRect.h = 0;
	}

	const int resize = s_moveRect.w != w || s_moveRect.h != h;

	s_moveRect.x = dst_x;
	s_moveRect.y = dst_y;
	s_moveRect.w = w;
	s_moveRect.h = h;

	if (resize)
	{
		glBindTexture(GL_TEXTURE_2D, s_moveTexture);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glBindTexture(GL_TEXTURE_2D, g_lastBoundTexture);
	}

	// the place in the window
	float windowX = 0.0f;
	float windowW = (float)g_windowWidth;
#if USE_PGXP
	// the 2D screen keeps its shape
	windowW = (float)g_windowHeight / PSX_SCREEN_ASPECT;
	windowX = ((float)g_windowWidth - windowW) * 0.5f;
#endif
	const float scaleX = windowW / (float)screen->w;
	const float scaleY = (float)g_windowHeight / (float)screen->h;

	const int left = (int)(windowX + (rect->x - screen->x) * scaleX);
	const int right = (int)(windowX + (rect->x - screen->x + w) * scaleX);
	const int top = g_windowHeight - (int)((rect->y - screen->y) * scaleY);
	const int bottom = g_windowHeight - (int)((rect->y - screen->y + h) * scaleY);

	// the scissor would cut the copy too; each split sets its own
	GR_SetScissorState(0);

	glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);
	glBindFramebuffer(GL_DRAW_FRAMEBUFFER, s_moveFramebuffer);

	if (resize)
		glFramebufferTexture2D(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, s_moveTexture, 0);

	// the top line first, as in VRAM
	glBlitFramebuffer(left, top, right, bottom, 0, 0, w, h, GL_COLOR_BUFFER_BIT, GL_NEAREST);

	// the GPU puts it to the buffer when it gets there, nothing waits here
	glBindFramebuffer(GL_READ_FRAMEBUFFER, s_moveFramebuffer);
	glBindBuffer(GL_PIXEL_PACK_BUFFER, s_moveBuffer);
	glBufferData(GL_PIXEL_PACK_BUFFER, w * h * 4, NULL, GL_STREAM_READ);
	glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, 0);
	glBindBuffer(GL_PIXEL_PACK_BUFFER, 0);

	glBindFramebuffer(GL_FRAMEBUFFER, g_PreviousOffscreenState ? g_glOffscreenFramebuffer : 0);

	s_movePending = 1;
#elif USE_OPENGL
	/* Tenchu port (ES 2.0): the same copy from the scene framebuffer, read back at once */
	const int w = rect->w;
	const int h = rect->h;
	static int s_logged = 0;
	if (!s_logged++) eprintinfo("ES2: first screen-to-VRAM move %dx%d\n", w, h);

	if (w <= 0 || h <= 0 || dst_x < 0 || dst_y < 0 || dst_x + w > VRAM_WIDTH || dst_y + h > VRAM_HEIGHT)
		return;

	if (!s_moveTexture)
	{
		glGenTextures(1, &s_moveTexture);
		glGenFramebuffers(1, &s_moveFramebuffer);
		s_moveRect.w = s_moveRect.h = 0;
	}

	if (s_moveRect.w != w || s_moveRect.h != h)
	{
		glBindTexture(GL_TEXTURE_2D, s_moveTexture);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		glBindTexture(GL_TEXTURE_2D, g_lastBoundTexture == (TextureID)-1 ? 0 : g_lastBoundTexture);

		GLint prevFb = 0;
		glGetIntegerv(GL_FRAMEBUFFER_BINDING, &prevFb);
		glBindFramebuffer(GL_FRAMEBUFFER, s_moveFramebuffer);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, s_moveTexture, 0);
		glBindFramebuffer(GL_FRAMEBUFFER, prevFb);
	}

	s_moveRect.x = dst_x;
	s_moveRect.y = dst_y;
	s_moveRect.w = w;
	s_moveRect.h = h;

	// the place in the scene framebuffer (widescreen: the middle)
	float windowX = 0.0f;
	float windowW = (float)SCENE_W;
	GR_ScreenArea(&windowX, &windowW);
#if USE_PGXP
	windowW = (float)SCENE_H / PSX_SCREEN_ASPECT;
	windowX = ((float)SCENE_W - windowW) * 0.5f;
#endif
	const float scaleX = windowW / (float)screen->w;
	const float scaleY = (float)SCENE_H / (float)screen->h;

	const int left = (int)(windowX + (rect->x - screen->x) * scaleX);
	const int right = (int)(windowX + (rect->x - screen->x + w) * scaleX);
	const int top = SCENE_H - (int)((rect->y - screen->y) * scaleY);
	const int bottom = SCENE_H - (int)((rect->y - screen->y + h) * scaleY);

	GR_SetScissorState(0);

	// the top line first, as in VRAM
	GR_BlitTexture(s_sceneTexture, left, top, right, bottom, s_moveFramebuffer, w, h, 0, 0, w, h, GL_NEAREST);

	const u_char* src = GR_ReadPixelsRGBA(s_moveFramebuffer, 0, 0, w, h);

	for (int i = 0; i < h; i++)
	{
		u_short* dst = vram + (dst_y + i) * VRAM_WIDTH + dst_x;

		for (int j = 0; j < w; j++, src += 4)
			*dst++ = (src[0] >> 3) | ((src[1] >> 3) << 5) | ((src[2] >> 3) << 10);
	}

	vram_need_update = 1;
#else
	GR_CopyVRAM(NULL, rect->x, rect->y, rect->w, rect->h, dst_x, dst_y);
#endif
}

/* Tenchu port: the part of VRAM the CPU wrote (LoadImage) since GR_ShowVRAMWrites; w 0: none */
static RECT16 s_vramWritten = { 0, 0, 0, 0 };

void GR_CopyVRAM(unsigned short* src, int x, int y, int w, int h, int dst_x, int dst_y)
{
	vram_need_update = 1;
	DropScreenMove(dst_x, dst_y, w, h);

	// Tenchu port: see GR_ShowVRAMWrites; only the part in the drawing area counts (not the textures)
	if (src)
	{
		const RECT16& clip = activeDrawEnv.clip;
		int x0 = dst_x > clip.x ? dst_x : clip.x;
		int y0 = dst_y > clip.y ? dst_y : clip.y;
		int x1 = dst_x + w < clip.x + clip.w ? dst_x + w : clip.x + clip.w;
		int y1 = dst_y + h < clip.y + clip.h ? dst_y + h : clip.y + clip.h;

		if (x1 > x0 && y1 > y0)
		{
			if (s_vramWritten.w != 0)
			{
				if (s_vramWritten.x < x0) x0 = s_vramWritten.x;
				if (s_vramWritten.y < y0) y0 = s_vramWritten.y;
				if (s_vramWritten.x + s_vramWritten.w > x1) x1 = s_vramWritten.x + s_vramWritten.w;
				if (s_vramWritten.y + s_vramWritten.h > y1) y1 = s_vramWritten.y + s_vramWritten.h;
			}

			s_vramWritten.x = x0;
			s_vramWritten.y = y0;
			s_vramWritten.w = x1 - x0;
			s_vramWritten.h = y1 - y0;
		}
	}

	int stride = w;

	if (!src)
	{
		framebuffer_need_update = 1;

		/* Tenchu port: the GPU masks a VRAM-to-VRAM copy's coordinates and sizes and wraps around VRAM
		   (psx-spx, GP0(80h)); a copy that leaves VRAM is done pixel by pixel with that wrap */
		x &= VRAM_WIDTH - 1; y &= VRAM_HEIGHT - 1; dst_x &= VRAM_WIDTH - 1; dst_y &= VRAM_HEIGHT - 1;
		w = ((w - 1) & (VRAM_WIDTH - 1)) + 1; h = ((h - 1) & (VRAM_HEIGHT - 1)) + 1;
		if (x + w > VRAM_WIDTH || dst_x + w > VRAM_WIDTH || y + h > VRAM_HEIGHT || dst_y + h > VRAM_HEIGHT)
		{
			if (getenv("TENCHU_MOVELOG")) eprintf("VRAM move %d,%d %dx%d -> %d,%d wraps\n", x, y, w, h, dst_x, dst_y);
			for (int i = 0; i < h; i++)
				for (int j = 0; j < w; j++)
					vram[((dst_y + i) & (VRAM_HEIGHT - 1)) * VRAM_WIDTH + ((dst_x + j) & (VRAM_WIDTH - 1))] =
						vram[((y + i) & (VRAM_HEIGHT - 1)) * VRAM_WIDTH + ((x + j) & (VRAM_WIDTH - 1))];
			return;
		}

		src = vram;
		stride = VRAM_WIDTH;
	}

	src += x + y * stride;

	unsigned short* dst = vram + dst_x + dst_y * VRAM_WIDTH;

	for (int i = 0; i < h; i++) {
		SDL_memcpy(dst, src, w * sizeof(short));
		dst += VRAM_WIDTH;
		src += stride;
	}
}

void GR_ReadVRAM(unsigned short* dst, int x, int y, int dst_w, int dst_h)
{
	unsigned short* src = vram + x + VRAM_WIDTH * y;

	FinishScreenMove();

	for (int i = 0; i < dst_h; i++) {
		SDL_memcpy(dst, src, dst_w * sizeof(short));
		dst += dst_w;
		src += VRAM_WIDTH;
	}
}

void GR_UpdateVRAM()
{
	FinishScreenMove();

	if (!vram_need_update)
		return;

	vram_need_update = 0;

#if USE_OPENGL
	g_vramTexture = g_vramTexturesDouble[g_vramTextureIdx];
	g_vramTextureIdx++;
	g_vramTextureIdx &= 1;

	glBindTexture(GL_TEXTURE_2D, g_vramTexture);

#if defined(RENDERER_OGL)
	glTexImage2D(GL_TEXTURE_2D, 0, VRAM_INTERNAL_FORMAT, VRAM_WIDTH, VRAM_HEIGHT, 0, VRAM_FORMAT, GL_UNSIGNED_BYTE, vram);
#else
	glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, VRAM_WIDTH, VRAM_HEIGHT, VRAM_FORMAT, GL_UNSIGNED_BYTE, vram);
#endif

#endif
}

/* Tenchu port: the window is the drawing area of the 16 bit screen, drawn by the GPU; what the CPU wrote
   into that area of VRAM (LoadImage: the 16 bit movies of MENU / ENDING, drawn on by the subtitles) is put
   into the window before the primitives, as they are drawn over it on the PSX. clip: the drawing area. */
void GR_ShowVRAMWrites(int clipX, int clipY, int clipW, int clipH);

/* Tenchu port: a scene started by immediate drawing (DrawPrim) begins with what VRAM holds in the
   drawing area, as on the PSX (the pause screen draws over the last game frame). */
void GR_ShowVRAMArea(int x, int y, int w, int h)
{
	GR_ReadFramebufferDataToVRAM();
	s_vramWritten.x = x; s_vramWritten.y = y; s_vramWritten.w = w; s_vramWritten.h = h;
	GR_ShowVRAMWrites(x, y, w, h);
}

void GR_ShowVRAMWrites(int clipX, int clipY, int clipW, int clipH)
{
	RECT16 r = s_vramWritten;
	s_vramWritten.w = 0;

	if (r.w == 0 || clipW <= 0 || clipH <= 0)
		return;

	// the part in the drawing area
	int x0 = r.x > clipX ? r.x : clipX;
	int y0 = r.y > clipY ? r.y : clipY;
	int x1 = r.x + r.w < clipX + clipW ? r.x + r.w : clipX + clipW;
	int y1 = r.y + r.h < clipY + clipH ? r.y + r.h : clipY + clipH;

	if (x1 > VRAM_WIDTH) x1 = VRAM_WIDTH;
	if (y1 > VRAM_HEIGHT) y1 = VRAM_HEIGHT;

	const int w = x1 - x0;
	const int h = y1 - y0;

	if (w <= 0 || h <= 0)
		return;

#if USE_OPENGL
	static GLuint s_texture = 0;
	static GLuint s_framebuffer = 0;
	static u_char s_pixels[VRAM_WIDTH * VRAM_HEIGHT * 4];

	u_char* dst = s_pixels;

	for (int i = 0; i < h; i++)
	{
		const unsigned short* src = vram + (y0 + i) * VRAM_WIDTH + x0;

		for (int j = 0; j < w; j++)
		{
			const int c = *src++;
			*dst++ = (u_char)((c & 31) * 255 / 31);
			*dst++ = (u_char)(((c >> 5) & 31) * 255 / 31);
			*dst++ = (u_char)(((c >> 10) & 31) * 255 / 31);
			*dst++ = 255;
		}
	}

	static int s_generation = 0;
	if (!s_texture || s_generation != g_glGeneration)	// first use, or a new GL context
	{
		s_generation = g_glGeneration;
		glGenTextures(1, &s_texture);
		glGenFramebuffers(1, &s_framebuffer);
	}

	glBindTexture(GL_TEXTURE_2D, s_texture);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, s_pixels);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);	// no mipmaps
	glBindTexture(GL_TEXTURE_2D, 0);
	g_lastBoundTexture = 0;

	int windowX = 0;
	int windowW = SCENE_W;
	{
		float ax, aw;		// widescreen: the middle
		GR_ScreenArea(&ax, &aw);
		windowX = (int)(ax + 0.5f);
		windowW = (int)(aw + 0.5f);
	}
#if USE_PGXP
	// the 2D screen keeps its shape
	windowW = (int)(SCENE_H / PSX_SCREEN_ASPECT);
	windowX = (SCENE_W - windowW) / 2;
#endif

	const int wx0 = windowX + (x0 - clipX) * windowW / clipW;
	const int wx1 = windowX + (x1 - clipX) * windowW / clipW;
	const int wy0 = SCENE_H - (y0 - clipY) * SCENE_H / clipH;	// GL: from the bottom
	const int wy1 = SCENE_H - (y1 - clipY) * SCENE_H / clipH;

	GR_SetScissorState(0);
#if USE_FRAMEBUFFER_BLIT
	glBindFramebuffer(GL_READ_FRAMEBUFFER, s_framebuffer);
	glFramebufferTexture2D(GL_READ_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, s_texture, 0);
	glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);

	glBlitFramebuffer(0, 0, w, h, wx0, wy0, wx1, wy1,
		GL_COLOR_BUFFER_BIT, g_cfg_bilinearFiltering ? GL_LINEAR : GL_NEAREST);

	glBindFramebuffer(GL_FRAMEBUFFER, 0);
#else
	(void)s_framebuffer;
	GR_BlitTexture(s_texture, 0, 0, w, h, s_sceneFramebuffer, s_sceneWidth, s_sceneHeight, wx0, wy0, wx1, wy1,
		g_cfg_bilinearFiltering ? GL_LINEAR : GL_NEAREST);
#endif
#endif
}

// Draws a 24 bit display (DISPENV.isrgb24) to the window; x is in 16 bit pixels, w in 24 bit ones. w 0: black
void GR_ShowVRAM24(int x, int y, int w, int h)
{
	// the stored 16 bit frame is not on the screen any more, it must not be read back over the picture
	framebuffer_need_update = 0;

#if USE_OPENGL
	GR_SetScissorState(0);
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT);

#if 1	// Tenchu port: ES 2.0 too (GR_BlitTexture)
	static GLuint s_texture = 0;
	static GLuint s_framebuffer = 0;
	static u_char s_pixels[VRAM_WIDTH * VRAM_HEIGHT * 4];

	if (w > (VRAM_WIDTH - x) * 2 / 3)
		w = (VRAM_WIDTH - x) * 2 / 3;

	if (h > VRAM_HEIGHT - y)
		h = VRAM_HEIGHT - y;

	if (w <= 0 || h <= 0)
		return;

	u_char* dst = s_pixels;

	for (int i = 0; i < h; i++)
	{
		const u_char* src = (const u_char*)(vram + (y + i) * VRAM_WIDTH + x);

		for (int j = 0; j < w; j++)
		{
			*dst++ = *src++;
			*dst++ = *src++;
			*dst++ = *src++;
			*dst++ = 255;
		}
	}

	static int s_generation = 0;
	if (!s_texture || s_generation != g_glGeneration)	// first use, or a new GL context
	{
		s_generation = g_glGeneration;
		glGenTextures(1, &s_texture);
		glGenFramebuffers(1, &s_framebuffer);
	}

	glBindTexture(GL_TEXTURE_2D, s_texture);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, s_pixels);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);	// no mipmaps
	glBindTexture(GL_TEXTURE_2D, 0);
	g_lastBoundTexture = 0;

	int windowX = 0;
	int windowW = SCENE_W;
	{
		float ax, aw;		// widescreen: the middle
		GR_ScreenArea(&ax, &aw);
		windowX = (int)(ax + 0.5f);
		windowW = (int)(aw + 0.5f);
	}
#if USE_PGXP
	// the 2D screen keeps its shape
	windowW = (int)(SCENE_H / PSX_SCREEN_ASPECT);
	windowX = (SCENE_W - windowW) / 2;
#endif

#if USE_FRAMEBUFFER_BLIT
	glBindFramebuffer(GL_READ_FRAMEBUFFER, s_framebuffer);
	glFramebufferTexture2D(GL_READ_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, s_texture, 0);
	glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);

	glBlitFramebuffer(0, 0, w, h, windowX, SCENE_H, windowX + windowW, 0,
		GL_COLOR_BUFFER_BIT, g_cfg_bilinearFiltering ? GL_LINEAR : GL_NEAREST);

	glBindFramebuffer(GL_FRAMEBUFFER, 0);
#else
	(void)s_framebuffer;
	GR_BlitTexture(s_texture, 0, 0, w, h, s_sceneFramebuffer, s_sceneWidth, s_sceneHeight,
		windowX, SCENE_H, windowX + windowW, 0, g_cfg_bilinearFiltering ? GL_LINEAR : GL_NEAREST);
#endif
#endif
#endif
}

/* Tenchu port: TENCHU_SHOT=<n>[,<n>...] saves the window at those presented frames as
   tenchu_shot_<n>.ppm (in the current directory) */
extern "C" int g_tenchuFrame;
int g_tenchuFrame = 0;		/* presented frames (TENCHU_SHOT, TENCHU_PAD) */

/* TENCHU_CLOCK=vblank: TENCHU_SHOT / TENCHU_PAD count vertical blanks (real time, 60 a second) instead of
   presented frames, which drift with the renderer's speed and loading; a time that is passed between two
   presents is taken at the next one */
extern "C" int VSync(int mode);
extern "C" int PsyX_TestClock()
{
	static int vbl = -1;
	if (vbl < 0) { const char* e = getenv("TENCHU_CLOCK"); vbl = e && !strcmp(e, "vblank"); }
	return vbl ? VSync(-1) : g_tenchuFrame;
}

static void TenchuScreenshot()
{
	static const char* spec = getenv("TENCHU_SHOT");
	g_tenchuFrame++;
	if (!spec) return;
	const int now = PsyX_TestClock();
	static int s_taken[64], s_ntaken;
	int frame = -1;
	for (const char* c = spec; *c; )
	{
		const int at = atoi(c);
		int done = 0;
		for (int k = 0; k < s_ntaken; k++) done |= s_taken[k] == at;
		if (!done && now >= at && (frame < 0 || at < frame)) frame = at;
		const char* comma = strchr(c, ',');
		if (!comma) break;
		c = comma + 1;
	}
	if (frame < 0) return;
	if (s_ntaken < 64) s_taken[s_ntaken++] = frame;
	int w = 0, h = 0;
	SDL_GL_GetDrawableSize(g_window, &w, &h);
#if USE_SCENE_FBO
	// the picture is in the scene framebuffer
	GLint prevFb = 0;
	glGetIntegerv(GL_FRAMEBUFFER_BINDING, &prevFb);
	glBindFramebuffer(GL_FRAMEBUFFER, s_sceneFramebuffer);
	w = s_sceneWidth;
	h = s_sceneHeight;
#endif
	// RGBA: the only format ES 2.0 is sure to read
	unsigned char* px = (unsigned char*)malloc((size_t)w * h * 4);
	glPixelStorei(GL_PACK_ALIGNMENT, 4);
	glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, px);
	for (size_t i = 0; i < (size_t)w * h; i++)
		memmove(px + i * 3, px + i * 4, 3);
#if USE_SCENE_FBO
	glBindFramebuffer(GL_FRAMEBUFFER, prevFb);
#endif
	char name[64];
	snprintf(name, sizeof name, "tenchu_shot_%d.ppm", frame);
	FILE* f = fopen(name, "wb");
	if (f) {
		fprintf(f, "P6\n%d %d\n255\n", w, h);
		for (int y = h - 1; y >= 0; y--) fwrite(px + (size_t)y * w * 3, 1, (size_t)w * 3, f);
		fclose(f);
		eprintinfo("screenshot %s\n", name);
	}
	free(px);
	if (getenv("TENCHU_VRAMDUMP")) {   /* Tenchu port, debugging: raw 1024x512 16-bit VRAM next to the screenshot */
		snprintf(name, sizeof name, "tenchu_vram_%d.bin", frame);
		FILE* v = fopen(name, "wb");
		if (v) { fwrite(vram, 2, VRAM_WIDTH * VRAM_HEIGHT, v); fclose(v); }
	}
}

void GR_SwapWindow()
{
	TenchuScreenshot();
#if USE_OPENGL && USE_SCENE_FBO
	// Tenchu port (ES 2.0): the scene to the window
	{
		int dw = 0, dh = 0;
		SDL_GL_GetDrawableSize(g_window, &dw, &dh);
		// 4:3, centred, black bars on the other sides (a wide phone: left and right)
		int rw = 0, rh = 0;
		GR_FitAspect(dw, dh, &rw, &rh);
		const int rx = (dw - rw) / 2, ry = (dh - rh) / 2;
		if (rw != dw || rh != dh)
		{
			GLint prevFb = 0;
			glGetIntegerv(GL_FRAMEBUFFER_BINDING, &prevFb);
			glBindFramebuffer(GL_FRAMEBUFFER, 0);
			const GLboolean sc = glIsEnabled(GL_SCISSOR_TEST);
			if (sc) glDisable(GL_SCISSOR_TEST);
			glClearColor(0.0f, 0.0f, 0.0f, 1.0f);	// every other clear sets its own colour
			glClear(GL_COLOR_BUFFER_BIT);
			if (sc) glEnable(GL_SCISSOR_TEST);
			glBindFramebuffer(GL_FRAMEBUFFER, prevFb);
		}
		// the same size or whole multiples (640x480 from 320x240) keep the pixels sharp; others are filtered
		const int whole = s_sceneWidth > 0 && s_sceneHeight > 0 &&
			rw % s_sceneWidth == 0 && rh % s_sceneHeight == 0;
		GR_BlitTexture(s_sceneTexture, 0, 0, s_sceneWidth, s_sceneHeight, 0, dw, dh, rx, ry, rx + rw, ry + rh,
			(whole && !g_cfg_bilinearFiltering) ? GL_NEAREST : GL_LINEAR);
	}
#endif
#if defined(RENDERER_OGL) || defined(RENDERER_OGLES)
	SDL_GL_SwapWindow(g_window);
#endif

	//glFinish();
}

/* Tenchu port, native 3D: depth state of a draw split (0 off, 1 test, 2 test and write); LEQUAL */
void GR_SetDepthMode(int mode)
{
#if USE_OPENGL
	if (mode == 0)
	{
		glDisable(GL_DEPTH_TEST);
		glDepthMask(GL_TRUE);
	}
	else
	{
		glEnable(GL_DEPTH_TEST);
		glDepthFunc(GL_LEQUAL);
		glDepthMask(mode == 2 ? GL_TRUE : GL_FALSE);
	}
	g_PreviousDepthMode = -1;
#endif
}

void GR_EnableDepth(int enable)
{
	if (g_PreviousDepthMode == enable)
		return;

	g_PreviousDepthMode = enable;

#if USE_OPENGL
	if (enable && g_cfg_pgxpZBuffer)
		glEnable(GL_DEPTH_TEST);
	else
		glDisable(GL_DEPTH_TEST);
#endif
}

void GR_SetStencilMode(int drawPrim)
{
	if (g_PreviousStencilMode == drawPrim)
		return;

	g_PreviousStencilMode = drawPrim;

#if USE_OPENGL
	if (drawPrim)
	{
		glStencilFunc(GL_ALWAYS, 1, 0x10);
		glStencilOp(GL_REPLACE, GL_REPLACE, GL_REPLACE);
	}
	else
	{
		glStencilFunc(GL_NOTEQUAL, 1, 0xFF);
		glStencilOp(GL_REPLACE, GL_KEEP, GL_KEEP);
	}
#endif
}

void GR_SetBlendMode(BlendMode blendMode)
{
	if (g_PreviousBlendMode == blendMode)
		return;

#if USE_OPENGL
	if (blendMode == BM_NONE)
	{
		if (g_PreviousBlendMode != BM_NONE)
		{
			glBlendColor(1.f, 1.f, 1.f, 1.f);
			glDisable(GL_BLEND);
		}

		g_PreviousBlendMode = blendMode;
		GR_EnableDepth(1);
		return;
	}
	else
	{
		if(g_PreviousBlendMode == BM_NONE)
		{
			glBlendColor(0.25f, 0.25f, 0.25f, 0.5f);
			glEnable(GL_BLEND);
		}

		g_PreviousBlendMode = blendMode;
		GR_EnableDepth(0);
	}

	glBlendEquationSeparate(blendMode == BM_SUBTRACT ? GL_FUNC_REVERSE_SUBTRACT : GL_FUNC_ADD, GL_FUNC_ADD);
	switch (blendMode) {
	case BM_AVERAGE:
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		break;
	case BM_ADD:
	case BM_SUBTRACT:
		glBlendFunc(GL_ONE, GL_ONE);
		break;
	case BM_ADD_QUATER_SOURCE:
		glBlendFunc(GL_CONSTANT_ALPHA, GL_ONE); 
		break;
	}
#endif

	g_PreviousBlendMode = blendMode;
}

void GR_SetPolygonOffset(float ofs)
{
#if USE_OPENGL
	if (ofs == 0.0f)
	{
		glDisable(GL_POLYGON_OFFSET_FILL);
	}
	else
	{
		glEnable(GL_POLYGON_OFFSET_FILL);
		glPolygonOffset(0.0f, ofs);
	}
#endif
}

void GR_SetViewPort(int x, int y, int width, int height)
{
#if USE_OPENGL
	glViewport(x, y, width, height);
#endif
}

void GR_SetWireframe(int enable)
{
#if defined(RENDERER_OGL)
	glPolygonMode(GL_FRONT_AND_BACK, enable ? GL_LINE : GL_FILL);
#endif
}

static void GR_SetVertexAttribs();

void GR_BindVertexBuffer()
{
#if USE_OPENGL
#if USE_VAO
	glBindVertexArray(g_glVertexArray[g_curVertexBuffer]);
#endif
#if USE_SCENE_FBO
	s_vertexAttribsSet = 1;
#endif
	GR_SetVertexAttribs();

	g_curVertexBuffer++;
	g_curVertexBuffer &= 1;
#else
#error
#endif
}

// the attributes of GrVertex, from the bound GL_ARRAY_BUFFER
static void GR_SetVertexAttribs()
{
#if USE_OPENGL
	glEnableVertexAttribArray(a_position);
	glEnableVertexAttribArray(a_texcoord);
	glEnableVertexAttribArray(a_color);
	glEnableVertexAttribArray(a_extra);

#if USE_PGXP
	glVertexAttribPointer(a_position, 4, GL_FLOAT, GL_FALSE, sizeof(GrVertex), &((GrVertex*)NULL)->x);
	glVertexAttribPointer(a_zw, 4, GL_FLOAT, GL_FALSE, sizeof(GrVertex), &((GrVertex*)NULL)->z);

	glEnableVertexAttribArray(a_zw);
#else
	glVertexAttribPointer(a_position, 4, GL_SHORT, GL_FALSE, sizeof(GrVertex), &((GrVertex*)NULL)->x);
	glVertexAttribPointer(a_zw, 4, GL_FLOAT, GL_FALSE, sizeof(GrVertex), &((GrVertex*)NULL)->pgx);	// Tenchu port: PGXP, native 3D depth
	glEnableVertexAttribArray(a_zw);
#endif
	glVertexAttribPointer(a_texcoord, 4, GL_UNSIGNED_BYTE, GL_FALSE, sizeof(GrVertex), &((GrVertex*)NULL)->u);
	glVertexAttribPointer(a_color, 4, GL_UNSIGNED_BYTE, GL_TRUE, sizeof(GrVertex), &((GrVertex*)NULL)->r);
	glVertexAttribPointer(a_extra, 4, GL_BYTE, GL_FALSE, sizeof(GrVertex), &((GrVertex*)NULL)->tcx);
#endif
}

void GR_UpdateVertexBuffer(const GrVertex* vertices, int num_vertices)
{
	if (num_vertices >= MAX_VERTEX_BUFFER_SIZE)
	{
		eprinterr("MAX_VERTEX_BUFFER_SIZE reached, expect rendering errors\n");
		num_vertices = MAX_VERTEX_BUFFER_SIZE;
	}

	//assert(num_vertices <= MAX_VERTEX_BUFFER_SIZE);
	GR_BindVertexBuffer();

#if USE_OPENGL
	glBufferSubData(GL_ARRAY_BUFFER, 0, num_vertices * sizeof(GrVertex), vertices);
#else
#error
#endif
}

void GR_DrawTriangles(int start_vertex, int triangles)
{
#if USE_OPENGL
	glDrawArrays(GL_TRIANGLES, start_vertex, triangles * 3);
#else
#error
#endif
}

void GR_PushDebugLabel(const char* label)
{
#if USE_OPENGL && !defined(__EMSCRIPTEN__) && !defined(PSYX_GLES2_LOADER) && defined(GL_DEBUG_SOURCE_APPLICATION)
	if (!glPushDebugGroup)
		return;
	glPushDebugGroup(GL_DEBUG_SOURCE_APPLICATION, 0x8000, strlen(label), label);
#endif
}

void GR_PopDebugLabel()
{
#if USE_OPENGL && !defined(__EMSCRIPTEN__) && !defined(PSYX_GLES2_LOADER) && defined(GL_DEBUG_SOURCE_APPLICATION)
	if (!glPopDebugGroup)
		return;
	glPopDebugGroup();
#endif
}