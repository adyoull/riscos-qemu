#include <GL/gl.h>
#include <GL/glext.h>
#include <EGL/egl.h>
#include <string.h>
static int ok(void){return 1;}
static void iv(GLuint a,GLenum b,GLint*c){*c=1;}
static GLenum complete(GLenum t){return GL_FRAMEBUFFER_COMPLETE;}
static void gen(GLsizei n,GLuint*p){static GLuint k=1;while(n--)*p++=k++;}
void*eglGetProcAddress_(const char*n){ if(strstr(n,"glGet")&&strstr(n,"iv"))return iv; if(strstr(n,"CheckFramebuffer"))return complete; if(strstr(n,"glGen"))return gen; return ok;}
__eglMustCastToProperFunctionPointerType eglGetProcAddress(const char*n){return (__eglMustCastToProperFunctionPointerType)eglGetProcAddress_(n);}
EGLBoolean eglBindAPI(EGLenum a){return 1;}
EGLBoolean eglChooseConfig(EGLDisplay d,const EGLint*a,EGLConfig*c,EGLint s,EGLint*n){*c=(void*)1;*n=1;return 1;}
EGLContext eglCreateContext(EGLDisplay d,EGLConfig c,EGLContext s,const EGLint*a){return (void*)1;}
EGLSurface eglCreatePbufferSurface(EGLDisplay d,EGLConfig c,const EGLint*a){return (void*)1;}
EGLBoolean eglDestroyContext(EGLDisplay d,EGLContext c){return 1;}
EGLBoolean eglDestroySurface(EGLDisplay d,EGLSurface c){return 1;}
EGLDisplay eglGetDisplay(EGLNativeDisplayType t){return (void*)1;}
EGLint eglGetError(void){return 0;}
EGLBoolean eglInitialize(EGLDisplay d,EGLint*a,EGLint*b){return 1;}
EGLBoolean eglMakeCurrent(EGLDisplay d,EGLSurface a,EGLSurface b,EGLContext c){return 1;}
EGLBoolean eglReleaseThread(void){return 1;}
const GLubyte*glGetString(GLenum e){return (const GLubyte*)"2.1 none";}
void glGenTextures(GLsizei n,GLuint*p){gen(n,p);}
#define N(f,a) void f a {}
N(glBindTexture,(GLenum a,GLuint b)) N(glClear,(GLbitfield a)) N(glClearColor,(GLfloat a,GLfloat b,GLfloat c,GLfloat d)) N(glClearDepth,(GLdouble a))
N(glColorMask,(GLboolean a,GLboolean b,GLboolean c,GLboolean d)) N(glDeleteTextures,(GLsizei n,const GLuint*p)) N(glDepthFunc,(GLenum a)) N(glDepthMask,(GLboolean a))
N(glDisable,(GLenum a)) N(glEnable,(GLenum a)) N(glDrawArrays,(GLenum a,GLint b,GLsizei c)) N(glFlush,(void)) N(glPixelStorei,(GLenum a,GLint b))
N(glReadPixels,(GLint a,GLint b,GLsizei c,GLsizei d,GLenum e,GLenum f,void*g)) N(glScissor,(GLint a,GLint b,GLsizei c,GLsizei d)) N(glViewport,(GLint a,GLint b,GLsizei c,GLsizei d))
N(glTexImage2D,(GLenum a,GLint b,GLint c,GLsizei d,GLsizei e,GLint f,GLenum g,GLenum h,const void*i)) N(glTexParameterf,(GLenum a,GLenum b,GLfloat c)) N(glTexParameteri,(GLenum a,GLenum b,GLint c))
N(glTexSubImage2D,(GLenum a,GLint b,GLint c,GLint d,GLsizei e,GLsizei f,GLenum g,GLenum h,const void*i))
