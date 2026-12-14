#ifndef PSYX_GLES2_H
#define PSYX_GLES2_H

/*
 * Tenchu port: OpenGL ES 2.0 entry points, loaded at run time with SDL_GL_GetProcAddress
 * (GR_InitialiseGLExt). Nothing links against libGLESv2: the same build works with Mesa (EGL or GLX
 * ES profile), ANGLE on Windows and the Android driver. Only OpenGL ES 2.0 core functions are listed;
 * anything else used by the renderer fails to compile in this configuration.
 */

#undef GL_GLEXT_PROTOTYPES
#ifndef GL_GLES_PROTOTYPES
#define GL_GLES_PROTOTYPES 0
#endif
#ifndef SDL_USE_BUILTIN_OPENGL_DEFINITIONS
#define SDL_USE_BUILTIN_OPENGL_DEFINITIONS 1	/* SDL's own copy of the Khronos ES 2 headers */
#endif
#include <SDL_opengles2.h>

#define PSYX_GLES2_FUNCTIONS(X) \
	X(PFNGLACTIVETEXTUREPROC,				glActiveTexture) \
	X(PFNGLATTACHSHADERPROC,				glAttachShader) \
	X(PFNGLBINDATTRIBLOCATIONPROC,			glBindAttribLocation) \
	X(PFNGLBINDBUFFERPROC,					glBindBuffer) \
	X(PFNGLBINDFRAMEBUFFERPROC,				glBindFramebuffer) \
	X(PFNGLBINDRENDERBUFFERPROC,			glBindRenderbuffer) \
	X(PFNGLBINDTEXTUREPROC,					glBindTexture) \
	X(PFNGLBLENDCOLORPROC,					glBlendColor) \
	X(PFNGLBLENDEQUATIONSEPARATEPROC,		glBlendEquationSeparate) \
	X(PFNGLBLENDFUNCPROC,					glBlendFunc) \
	X(PFNGLBUFFERDATAPROC,					glBufferData) \
	X(PFNGLBUFFERSUBDATAPROC,				glBufferSubData) \
	X(PFNGLCHECKFRAMEBUFFERSTATUSPROC,		glCheckFramebufferStatus) \
	X(PFNGLCLEARPROC,						glClear) \
	X(PFNGLCLEARCOLORPROC,					glClearColor) \
	X(PFNGLCLEARDEPTHFPROC,					glClearDepthf) \
	X(PFNGLCLEARSTENCILPROC,				glClearStencil) \
	X(PFNGLCOMPILESHADERPROC,				glCompileShader) \
	X(PFNGLCREATEPROGRAMPROC,				glCreateProgram) \
	X(PFNGLCREATESHADERPROC,				glCreateShader) \
	X(PFNGLDELETEBUFFERSPROC,				glDeleteBuffers) \
	X(PFNGLDELETEFRAMEBUFFERSPROC,			glDeleteFramebuffers) \
	X(PFNGLDELETEPROGRAMPROC,				glDeleteProgram) \
	X(PFNGLDELETERENDERBUFFERSPROC,			glDeleteRenderbuffers) \
	X(PFNGLDELETESHADERPROC,				glDeleteShader) \
	X(PFNGLDELETETEXTURESPROC,				glDeleteTextures) \
	X(PFNGLDEPTHFUNCPROC,					glDepthFunc) \
	X(PFNGLDEPTHMASKPROC,					glDepthMask) \
	X(PFNGLDISABLEPROC,						glDisable) \
	X(PFNGLDISABLEVERTEXATTRIBARRAYPROC,	glDisableVertexAttribArray) \
	X(PFNGLDRAWARRAYSPROC,					glDrawArrays) \
	X(PFNGLENABLEPROC,						glEnable) \
	X(PFNGLENABLEVERTEXATTRIBARRAYPROC,		glEnableVertexAttribArray) \
	X(PFNGLFINISHPROC,						glFinish) \
	X(PFNGLFLUSHPROC,						glFlush) \
	X(PFNGLFRAMEBUFFERRENDERBUFFERPROC,		glFramebufferRenderbuffer) \
	X(PFNGLFRAMEBUFFERTEXTURE2DPROC,		glFramebufferTexture2D) \
	X(PFNGLGENBUFFERSPROC,					glGenBuffers) \
	X(PFNGLGENFRAMEBUFFERSPROC,				glGenFramebuffers) \
	X(PFNGLGENRENDERBUFFERSPROC,			glGenRenderbuffers) \
	X(PFNGLGENTEXTURESPROC,					glGenTextures) \
	X(PFNGLGETERRORPROC,					glGetError) \
	X(PFNGLGETINTEGERVPROC,					glGetIntegerv) \
	X(PFNGLGETPROGRAMINFOLOGPROC,			glGetProgramInfoLog) \
	X(PFNGLGETPROGRAMIVPROC,				glGetProgramiv) \
	X(PFNGLGETSHADERINFOLOGPROC,			glGetShaderInfoLog) \
	X(PFNGLGETSHADERIVPROC,					glGetShaderiv) \
	X(PFNGLGETSTRINGPROC,					glGetString) \
	X(PFNGLGETSHADERPRECISIONFORMATPROC,	glGetShaderPrecisionFormat) \
	X(PFNGLGETUNIFORMLOCATIONPROC,			glGetUniformLocation) \
	X(PFNGLISENABLEDPROC,					glIsEnabled) \
	X(PFNGLLINKPROGRAMPROC,					glLinkProgram) \
	X(PFNGLPIXELSTOREIPROC,					glPixelStorei) \
	X(PFNGLPOLYGONOFFSETPROC,				glPolygonOffset) \
	X(PFNGLREADPIXELSPROC,					glReadPixels) \
	X(PFNGLRENDERBUFFERSTORAGEPROC,			glRenderbufferStorage) \
	X(PFNGLSCISSORPROC,						glScissor) \
	X(PFNGLSHADERSOURCEPROC,				glShaderSource) \
	X(PFNGLSTENCILFUNCPROC,					glStencilFunc) \
	X(PFNGLSTENCILOPPROC,					glStencilOp) \
	X(PFNGLTEXIMAGE2DPROC,					glTexImage2D) \
	X(PFNGLTEXPARAMETERIPROC,				glTexParameteri) \
	X(PFNGLTEXSUBIMAGE2DPROC,				glTexSubImage2D) \
	X(PFNGLUNIFORM1IPROC,					glUniform1i) \
	X(PFNGLUNIFORM1IVPROC,					glUniform1iv) \
	X(PFNGLUNIFORM2FVPROC,					glUniform2fv) \
	X(PFNGLUNIFORMMATRIX4FVPROC,			glUniformMatrix4fv) \
	X(PFNGLUSEPROGRAMPROC,					glUseProgram) \
	X(PFNGLVERTEXATTRIBPOINTERPROC,			glVertexAttribPointer) \
	X(PFNGLVIEWPORTPROC,					glViewport)

#if defined(_LANGUAGE_C_PLUS_PLUS)||defined(__cplusplus)||defined(c_plusplus)
extern "C" {
#endif

#define PSYX_GLES2_DECLARE(type, name) extern type psyx_##name;
PSYX_GLES2_FUNCTIONS(PSYX_GLES2_DECLARE)
#undef PSYX_GLES2_DECLARE

/* loads all of them from the current context; 0 if one is missing */
extern int PsyX_GLES2_Load(void);

#if defined(_LANGUAGE_C_PLUS_PLUS)||defined(__cplusplus)||defined(c_plusplus)
}
#endif

#define glActiveTexture				psyx_glActiveTexture
#define glAttachShader				psyx_glAttachShader
#define glBindAttribLocation		psyx_glBindAttribLocation
#define glBindBuffer				psyx_glBindBuffer
#define glBindFramebuffer			psyx_glBindFramebuffer
#define glBindRenderbuffer			psyx_glBindRenderbuffer
#define glBindTexture				psyx_glBindTexture
#define glBlendColor				psyx_glBlendColor
#define glBlendEquationSeparate		psyx_glBlendEquationSeparate
#define glBlendFunc					psyx_glBlendFunc
#define glBufferData				psyx_glBufferData
#define glBufferSubData				psyx_glBufferSubData
#define glCheckFramebufferStatus	psyx_glCheckFramebufferStatus
#define glClear						psyx_glClear
#define glClearColor				psyx_glClearColor
#define glClearDepthf				psyx_glClearDepthf
#define glClearStencil				psyx_glClearStencil
#define glCompileShader				psyx_glCompileShader
#define glCreateProgram				psyx_glCreateProgram
#define glCreateShader				psyx_glCreateShader
#define glDeleteBuffers				psyx_glDeleteBuffers
#define glDeleteFramebuffers		psyx_glDeleteFramebuffers
#define glDeleteProgram				psyx_glDeleteProgram
#define glDeleteRenderbuffers		psyx_glDeleteRenderbuffers
#define glDeleteShader				psyx_glDeleteShader
#define glDeleteTextures			psyx_glDeleteTextures
#define glDepthFunc					psyx_glDepthFunc
#define glDepthMask					psyx_glDepthMask
#define glDisable					psyx_glDisable
#define glDisableVertexAttribArray	psyx_glDisableVertexAttribArray
#define glDrawArrays				psyx_glDrawArrays
#define glEnable					psyx_glEnable
#define glEnableVertexAttribArray	psyx_glEnableVertexAttribArray
#define glFinish					psyx_glFinish
#define glFlush						psyx_glFlush
#define glFramebufferRenderbuffer	psyx_glFramebufferRenderbuffer
#define glFramebufferTexture2D		psyx_glFramebufferTexture2D
#define glGenBuffers				psyx_glGenBuffers
#define glGenFramebuffers			psyx_glGenFramebuffers
#define glGenRenderbuffers			psyx_glGenRenderbuffers
#define glGenTextures				psyx_glGenTextures
#define glGetError					psyx_glGetError
#define glGetIntegerv				psyx_glGetIntegerv
#define glGetProgramInfoLog			psyx_glGetProgramInfoLog
#define glGetProgramiv				psyx_glGetProgramiv
#define glGetShaderInfoLog			psyx_glGetShaderInfoLog
#define glGetShaderiv				psyx_glGetShaderiv
#define glGetString					psyx_glGetString
#define glGetShaderPrecisionFormat	psyx_glGetShaderPrecisionFormat
#define glGetUniformLocation		psyx_glGetUniformLocation
#define glIsEnabled					psyx_glIsEnabled
#define glLinkProgram				psyx_glLinkProgram
#define glPixelStorei				psyx_glPixelStorei
#define glPolygonOffset				psyx_glPolygonOffset
#define glReadPixels				psyx_glReadPixels
#define glRenderbufferStorage		psyx_glRenderbufferStorage
#define glScissor					psyx_glScissor
#define glShaderSource				psyx_glShaderSource
#define glStencilFunc				psyx_glStencilFunc
#define glStencilOp					psyx_glStencilOp
#define glTexImage2D				psyx_glTexImage2D
#define glTexParameteri				psyx_glTexParameteri
#define glTexSubImage2D				psyx_glTexSubImage2D
#define glUniform1i					psyx_glUniform1i
#define glUniform1iv				psyx_glUniform1iv
#define glUniform2fv				psyx_glUniform2fv
#define glUniformMatrix4fv			psyx_glUniformMatrix4fv
#define glUseProgram				psyx_glUseProgram
#define glVertexAttribPointer		psyx_glVertexAttribPointer
#define glViewport					psyx_glViewport

#endif // PSYX_GLES2_H
