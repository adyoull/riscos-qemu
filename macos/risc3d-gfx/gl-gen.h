/* Made by gltable.py from Khronos's prototypes: don't change it here */
enum {
    G_first = X_N,
    G_Accum,
    G_ActiveTexture,
    G_AlphaFunc,
    G_Begin,
    G_BlendColor,
    G_BlendEquation,
    G_BlendEquationSeparateATI,
    G_BlendFunc,
    G_BlendFuncSeparate,
    G_CallList,
    G_Clear,
    G_ClearAccum,
    G_ClearColor,
    G_ClearDepth,
    G_ClearIndex,
    G_ClearStencil,
    G_ClipPlane,
    G_Color3b,
    G_Color3f,
    G_Color3i,
    G_Color3s,
    G_Color3ub,
    G_Color3ui,
    G_Color3us,
    G_Color4b,
    G_Color4f,
    G_Color4i,
    G_Color4s,
    G_Color4ub,
    G_Color4ui,
    G_Color4us,
    G_ColorMask,
    G_ColorMaterial,
    G_CopyPixels,
    G_CopyTexImage1D,
    G_CopyTexImage2D,
    G_CopyTexSubImage1D,
    G_CopyTexSubImage2D,
    G_CullFace,
    G_DepthFunc,
    G_DepthMask,
    G_DepthRange,
    G_Disable,
    G_EdgeFlag,
    G_Enable,
    G_End,
    G_EndList,
    G_FogCoordf,
    G_Fogf,
    G_Fogfv,
    G_Fogi,
    G_Fogiv,
    G_FrontFace,
    G_Frustum,
    G_Hint,
    G_IndexMask,
    G_InitNames,
    G_LightModelf,
    G_LightModelfv,
    G_LightModeli,
    G_LightModeliv,
    G_Lightf,
    G_Lightfv,
    G_Lighti,
    G_Lightiv,
    G_LineStipple,
    G_LineWidth,
    G_ListBase,
    G_LoadIdentity,
    G_LoadMatrixf,
    G_LoadName,
    G_LoadTransposeMatrixf,
    G_LogicOp,
    G_Materialf,
    G_Materialfv,
    G_Materiali,
    G_Materialiv,
    G_MatrixMode,
    G_MultMatrixf,
    G_MultTransposeMatrixf,
    G_MultiTexCoord1f,
    G_MultiTexCoord1i,
    G_MultiTexCoord1s,
    G_MultiTexCoord2f,
    G_MultiTexCoord2i,
    G_MultiTexCoord2s,
    G_MultiTexCoord3f,
    G_MultiTexCoord3i,
    G_MultiTexCoord3s,
    G_MultiTexCoord4f,
    G_MultiTexCoord4i,
    G_MultiTexCoord4s,
    G_Normal3b,
    G_Normal3f,
    G_Normal3i,
    G_Normal3s,
    G_Ortho,
    G_PassThrough,
    G_PixelTransferf,
    G_PixelTransferi,
    G_PixelZoom,
    G_PointParameterf,
    G_PointParameterfv,
    G_PointSize,
    G_PolygonMode,
    G_PolygonOffset,
    G_PopAttrib,
    G_PopMatrix,
    G_PopName,
    G_PushAttrib,
    G_PushMatrix,
    G_PushName,
    G_RasterPos2f,
    G_RasterPos2i,
    G_RasterPos2s,
    G_RasterPos3f,
    G_RasterPos3i,
    G_RasterPos3s,
    G_RasterPos4f,
    G_RasterPos4i,
    G_RasterPos4s,
    G_Rectf,
    G_Recti,
    G_Rects,
    G_Rotated,
    G_Rotatef,
    G_SampleCoverage,
    G_Scaled,
    G_Scalef,
    G_Scissor,
    G_SecondaryColor3b,
    G_SecondaryColor3f,
    G_SecondaryColor3ub,
    G_ShadeModel,
    G_StencilFunc,
    G_StencilMask,
    G_StencilOp,
    G_TexCoord1f,
    G_TexCoord1i,
    G_TexCoord1s,
    G_TexCoord2f,
    G_TexCoord2i,
    G_TexCoord2s,
    G_TexCoord3f,
    G_TexCoord3i,
    G_TexCoord3s,
    G_TexCoord4f,
    G_TexCoord4i,
    G_TexCoord4s,
    G_TexEnvf,
    G_TexEnvfv,
    G_TexEnvi,
    G_TexEnviv,
    G_TexGend,
    G_TexGenfv,
    G_TexGenf,
    G_TexGeni,
    G_TexGeniv,
    G_TexParameterf,
    G_TexParameterfv,
    G_TexParameteri,
    G_TexParameteriv,
    G_Translated,
    G_Translatef,
    G_Vertex2f,
    G_Vertex2i,
    G_Vertex2s,
    G_Vertex3f,
    G_Vertex3i,
    G_Vertex3s,
    G_Vertex4f,
    G_Vertex4i,
    G_Vertex4s,
    G_Viewport,
    G_N
};

#ifdef GUEST
HIDE void glAccum(u32 op, float value)
{
    u32 *p = gput(G_Accum, 2);

    p[0] = op; ((float *)p)[1] = value;
}

HIDE void glActiveTexture(u32 texture)
{
    u32 *p = gput(G_ActiveTexture, 1);

    p[0] = texture;
}

HIDE void glAlphaFunc(u32 func, float ref)
{
    u32 *p = gput(G_AlphaFunc, 2);

    p[0] = func; ((float *)p)[1] = ref;
}

HIDE void glBegin(u32 mode)
{
    u32 *p = gput(G_Begin, 1);

    p[0] = mode;
}

HIDE void glBlendColor(float red, float green, float blue, float alpha)
{
    u32 *p = gput(G_BlendColor, 4);

    ((float *)p)[0] = red; ((float *)p)[1] = green; ((float *)p)[2] = blue; ((float *)p)[3] = alpha;
}

HIDE void glBlendEquation(u32 mode)
{
    u32 *p = gput(G_BlendEquation, 1);

    p[0] = mode;
}

HIDE void glBlendEquationSeparateATI(u32 modeRGB, u32 modeA)
{
    u32 *p = gput(G_BlendEquationSeparateATI, 2);

    p[0] = modeRGB; p[1] = modeA;
}

HIDE void glBlendFunc(u32 sfactor, u32 dfactor)
{
    u32 *p = gput(G_BlendFunc, 2);

    p[0] = sfactor; p[1] = dfactor;
}

HIDE void glBlendFuncSeparate(u32 a, u32 b, u32 c, u32 d)
{
    u32 *p = gput(G_BlendFuncSeparate, 4);

    p[0] = a; p[1] = b; p[2] = c; p[3] = d;
}

HIDE void glCallList(u32 list)
{
    u32 *p = gput(G_CallList, 1);

    p[0] = list;
}

HIDE void glClear(u32 mask)
{
    u32 *p = gput(G_Clear, 1);

    p[0] = mask;
}

HIDE void glClearAccum(float red, float green, float blue, float alpha)
{
    u32 *p = gput(G_ClearAccum, 4);

    ((float *)p)[0] = red; ((float *)p)[1] = green; ((float *)p)[2] = blue; ((float *)p)[3] = alpha;
}

HIDE void glClearColor(float red, float green, float blue, float alpha)
{
    u32 *p = gput(G_ClearColor, 4);

    ((float *)p)[0] = red; ((float *)p)[1] = green; ((float *)p)[2] = blue; ((float *)p)[3] = alpha;
}

HIDE void glClearDepth(double depth)
{
    u32 *p = gput(G_ClearDepth, 1);

    ((float *)p)[0] = depth;
}

HIDE void glClearIndex(float c)
{
    u32 *p = gput(G_ClearIndex, 1);

    ((float *)p)[0] = c;
}

HIDE void glClearStencil(u32 s)
{
    u32 *p = gput(G_ClearStencil, 1);

    p[0] = s;
}

HIDE void glClipPlane(u32 plane, const double *v)
{
    u32 *p = gput(G_ClipPlane, 5);

    p[0] = plane;
    ((float *)p)[1] = v[0];
    ((float *)p)[2] = v[1];
    ((float *)p)[3] = v[2];
    ((float *)p)[4] = v[3];
}

HIDE void glColor3b(u32 red, u32 green, u32 blue)
{
    u32 *p = gput(G_Color3b, 3);

    p[0] = red; p[1] = green; p[2] = blue;
}

HIDE void glColor3bv(const signed char *v)
{
    u32 *p = gput(G_Color3b, 3);

    p[0] = v[0]; p[1] = v[1]; p[2] = v[2];
}

HIDE void glColor3d(double red, double green, double blue)
{
    u32 *p = gput(G_Color3f, 3);

    ((float *)p)[0] = red; ((float *)p)[1] = green; ((float *)p)[2] = blue;
}

HIDE void glColor3dv(const double *v)
{
    u32 *p = gput(G_Color3f, 3);

    ((float *)p)[0] = v[0]; ((float *)p)[1] = v[1]; ((float *)p)[2] = v[2];
}

HIDE void glColor3f(float red, float green, float blue)
{
    u32 *p = gput(G_Color3f, 3);

    ((float *)p)[0] = red; ((float *)p)[1] = green; ((float *)p)[2] = blue;
}

HIDE void glColor3fv(const float *v)
{
    u32 *p = gput(G_Color3f, 3);

    p[0] = ((const u32 *)v)[0]; p[1] = ((const u32 *)v)[1]; p[2] = ((const u32 *)v)[2];
}

HIDE void glColor3i(u32 red, u32 green, u32 blue)
{
    u32 *p = gput(G_Color3i, 3);

    p[0] = red; p[1] = green; p[2] = blue;
}

HIDE void glColor3iv(const i32 *v)
{
    u32 *p = gput(G_Color3i, 3);

    p[0] = v[0]; p[1] = v[1]; p[2] = v[2];
}

HIDE void glColor3s(u32 red, u32 green, u32 blue)
{
    u32 *p = gput(G_Color3s, 3);

    p[0] = red; p[1] = green; p[2] = blue;
}

HIDE void glColor3sv(const i16 *v)
{
    u32 *p = gput(G_Color3s, 3);

    p[0] = v[0]; p[1] = v[1]; p[2] = v[2];
}

HIDE void glColor3ub(u32 red, u32 green, u32 blue)
{
    u32 *p = gput(G_Color3ub, 3);

    p[0] = red; p[1] = green; p[2] = blue;
}

HIDE void glColor3ubv(const u8 *v)
{
    u32 *p = gput(G_Color3ub, 3);

    p[0] = v[0]; p[1] = v[1]; p[2] = v[2];
}

HIDE void glColor3ui(u32 red, u32 green, u32 blue)
{
    u32 *p = gput(G_Color3ui, 3);

    p[0] = red; p[1] = green; p[2] = blue;
}

HIDE void glColor3uiv(const u32 *v)
{
    u32 *p = gput(G_Color3ui, 3);

    p[0] = v[0]; p[1] = v[1]; p[2] = v[2];
}

HIDE void glColor3us(u32 red, u32 green, u32 blue)
{
    u32 *p = gput(G_Color3us, 3);

    p[0] = red; p[1] = green; p[2] = blue;
}

HIDE void glColor3usv(const u16 *v)
{
    u32 *p = gput(G_Color3us, 3);

    p[0] = v[0]; p[1] = v[1]; p[2] = v[2];
}

HIDE void glColor4b(u32 red, u32 green, u32 blue, u32 alpha)
{
    u32 *p = gput(G_Color4b, 4);

    p[0] = red; p[1] = green; p[2] = blue; p[3] = alpha;
}

HIDE void glColor4bv(const signed char *v)
{
    u32 *p = gput(G_Color4b, 4);

    p[0] = v[0]; p[1] = v[1]; p[2] = v[2]; p[3] = v[3];
}

HIDE void glColor4d(double red, double green, double blue, double alpha)
{
    u32 *p = gput(G_Color4f, 4);

    ((float *)p)[0] = red; ((float *)p)[1] = green; ((float *)p)[2] = blue; ((float *)p)[3] = alpha;
}

HIDE void glColor4dv(const double *v)
{
    u32 *p = gput(G_Color4f, 4);

    ((float *)p)[0] = v[0]; ((float *)p)[1] = v[1]; ((float *)p)[2] = v[2]; ((float *)p)[3] = v[3];
}

HIDE void glColor4f(float red, float green, float blue, float alpha)
{
    u32 *p = gput(G_Color4f, 4);

    ((float *)p)[0] = red; ((float *)p)[1] = green; ((float *)p)[2] = blue; ((float *)p)[3] = alpha;
}

HIDE void glColor4fv(const float *v)
{
    u32 *p = gput(G_Color4f, 4);

    p[0] = ((const u32 *)v)[0]; p[1] = ((const u32 *)v)[1]; p[2] = ((const u32 *)v)[2]; p[3] = ((const u32 *)v)[3];
}

HIDE void glColor4i(u32 red, u32 green, u32 blue, u32 alpha)
{
    u32 *p = gput(G_Color4i, 4);

    p[0] = red; p[1] = green; p[2] = blue; p[3] = alpha;
}

HIDE void glColor4iv(const i32 *v)
{
    u32 *p = gput(G_Color4i, 4);

    p[0] = v[0]; p[1] = v[1]; p[2] = v[2]; p[3] = v[3];
}

HIDE void glColor4s(u32 red, u32 green, u32 blue, u32 alpha)
{
    u32 *p = gput(G_Color4s, 4);

    p[0] = red; p[1] = green; p[2] = blue; p[3] = alpha;
}

HIDE void glColor4sv(const i16 *v)
{
    u32 *p = gput(G_Color4s, 4);

    p[0] = v[0]; p[1] = v[1]; p[2] = v[2]; p[3] = v[3];
}

HIDE void glColor4ub(u32 red, u32 green, u32 blue, u32 alpha)
{
    u32 *p = gput(G_Color4ub, 4);

    p[0] = red; p[1] = green; p[2] = blue; p[3] = alpha;
}

HIDE void glColor4ubv(const u8 *v)
{
    u32 *p = gput(G_Color4ub, 4);

    p[0] = v[0]; p[1] = v[1]; p[2] = v[2]; p[3] = v[3];
}

HIDE void glColor4ui(u32 red, u32 green, u32 blue, u32 alpha)
{
    u32 *p = gput(G_Color4ui, 4);

    p[0] = red; p[1] = green; p[2] = blue; p[3] = alpha;
}

HIDE void glColor4uiv(const u32 *v)
{
    u32 *p = gput(G_Color4ui, 4);

    p[0] = v[0]; p[1] = v[1]; p[2] = v[2]; p[3] = v[3];
}

HIDE void glColor4us(u32 red, u32 green, u32 blue, u32 alpha)
{
    u32 *p = gput(G_Color4us, 4);

    p[0] = red; p[1] = green; p[2] = blue; p[3] = alpha;
}

HIDE void glColor4usv(const u16 *v)
{
    u32 *p = gput(G_Color4us, 4);

    p[0] = v[0]; p[1] = v[1]; p[2] = v[2]; p[3] = v[3];
}

HIDE void glColorMask(u32 red, u32 green, u32 blue, u32 alpha)
{
    u32 *p = gput(G_ColorMask, 4);

    p[0] = red; p[1] = green; p[2] = blue; p[3] = alpha;
}

HIDE void glColorMaterial(u32 face, u32 mode)
{
    u32 *p = gput(G_ColorMaterial, 2);

    p[0] = face; p[1] = mode;
}

HIDE void glCopyPixels(u32 x, u32 y, u32 width, u32 height, u32 type)
{
    u32 *p = gput(G_CopyPixels, 5);

    p[0] = x; p[1] = y; p[2] = width; p[3] = height; p[4] = type;
}

HIDE void glCopyTexImage1D(u32 target, u32 level, u32 internalformat, u32 x, u32 y, u32 width, u32 border)
{
    u32 *p = gput(G_CopyTexImage1D, 7);

    p[0] = target; p[1] = level; p[2] = internalformat; p[3] = x; p[4] = y; p[5] = width; p[6] = border;
}

HIDE void glCopyTexImage2D(u32 target, u32 level, u32 internalformat, u32 x, u32 y, u32 width, u32 height, u32 border)
{
    u32 *p = gput(G_CopyTexImage2D, 8);

    p[0] = target; p[1] = level; p[2] = internalformat; p[3] = x; p[4] = y; p[5] = width; p[6] = height; p[7] = border;
}

HIDE void glCopyTexSubImage1D(u32 target, u32 level, u32 xoffset, u32 x, u32 y, u32 width)
{
    u32 *p = gput(G_CopyTexSubImage1D, 6);

    p[0] = target; p[1] = level; p[2] = xoffset; p[3] = x; p[4] = y; p[5] = width;
}

HIDE void glCopyTexSubImage2D(u32 target, u32 level, u32 xoffset, u32 yoffset, u32 x, u32 y, u32 width, u32 height)
{
    u32 *p = gput(G_CopyTexSubImage2D, 8);

    p[0] = target; p[1] = level; p[2] = xoffset; p[3] = yoffset; p[4] = x; p[5] = y; p[6] = width; p[7] = height;
}

HIDE void glCullFace(u32 mode)
{
    u32 *p = gput(G_CullFace, 1);

    p[0] = mode;
}

HIDE void glDepthFunc(u32 func)
{
    u32 *p = gput(G_DepthFunc, 1);

    p[0] = func;
}

HIDE void glDepthMask(u32 flag)
{
    u32 *p = gput(G_DepthMask, 1);

    p[0] = flag;
}

HIDE void glDepthRange(double near_val, double far_val)
{
    u32 *p = gput(G_DepthRange, 2);

    ((float *)p)[0] = near_val; ((float *)p)[1] = far_val;
}

HIDE void glDisable(u32 cap)
{
    u32 *p = gput(G_Disable, 1);

    p[0] = cap;
}

HIDE void glEdgeFlag(u32 flag)
{
    u32 *p = gput(G_EdgeFlag, 1);

    p[0] = flag;
}

HIDE void glEnable(u32 cap)
{
    u32 *p = gput(G_Enable, 1);

    p[0] = cap;
}

HIDE void glEnd(void)
{
    gput(G_End, 0);
}

HIDE void glEndList(void)
{
    gput(G_EndList, 0);
}

HIDE void glFogCoordd(double coord)
{
    u32 *p = gput(G_FogCoordf, 1);

    ((float *)p)[0] = coord;
}

HIDE void glFogCoorddv(const double *v)
{
    u32 *p = gput(G_FogCoordf, 1);

    ((float *)p)[0] = v[0];
}

HIDE void glFogCoordf(float coord)
{
    u32 *p = gput(G_FogCoordf, 1);

    ((float *)p)[0] = coord;
}

HIDE void glFogCoordfv(const float *v)
{
    u32 *p = gput(G_FogCoordf, 1);

    p[0] = ((const u32 *)v)[0];
}

HIDE void glFogf(u32 pname, float param)
{
    u32 *p = gput(G_Fogf, 2);

    p[0] = pname; ((float *)p)[1] = param;
}

HIDE void glFogfv(u32 a, const u32 *v)
{
    u32 *p = gput(G_Fogfv, 5), i, n = a == 0xb66 ? 4 : 1;

    p[0] = a;
    for (i = 0; i < 4; i++) {
        p[1 + i] = i < n ? v[i] : 0;
    }
}

HIDE void glFogi(u32 pname, u32 param)
{
    u32 *p = gput(G_Fogi, 2);

    p[0] = pname; p[1] = param;
}

HIDE void glFogiv(u32 a, const i32 *v)
{
    u32 *p = gput(G_Fogiv, 5), i, n = a == 0xb66 ? 4 : 1;

    p[0] = a;
    for (i = 0; i < 4; i++) {
        p[1 + i] = i < n ? v[i] : 0;
    }
}

HIDE void glFrontFace(u32 mode)
{
    u32 *p = gput(G_FrontFace, 1);

    p[0] = mode;
}

HIDE void glFrustum(double left, double right, double bottom, double top, double near_val, double far_val)
{
    u32 *p = gput(G_Frustum, 6);

    ((float *)p)[0] = left; ((float *)p)[1] = right; ((float *)p)[2] = bottom; ((float *)p)[3] = top; ((float *)p)[4] = near_val; ((float *)p)[5] = far_val;
}

HIDE void glHint(u32 target, u32 mode)
{
    u32 *p = gput(G_Hint, 2);

    p[0] = target; p[1] = mode;
}

HIDE void glIndexMask(u32 mask)
{
    u32 *p = gput(G_IndexMask, 1);

    p[0] = mask;
}

HIDE void glInitNames(void)
{
    gput(G_InitNames, 0);
}

HIDE void glLightModelf(u32 pname, float param)
{
    u32 *p = gput(G_LightModelf, 2);

    p[0] = pname; ((float *)p)[1] = param;
}

HIDE void glLightModelfv(u32 a, const u32 *v)
{
    u32 *p = gput(G_LightModelfv, 5), i, n = a == 0xb53 ? 4 : 1;

    p[0] = a;
    for (i = 0; i < 4; i++) {
        p[1 + i] = i < n ? v[i] : 0;
    }
}

HIDE void glLightModeli(u32 pname, u32 param)
{
    u32 *p = gput(G_LightModeli, 2);

    p[0] = pname; p[1] = param;
}

HIDE void glLightModeliv(u32 a, const i32 *v)
{
    u32 *p = gput(G_LightModeliv, 5), i, n = a == 0xb53 ? 4 : 1;

    p[0] = a;
    for (i = 0; i < 4; i++) {
        p[1 + i] = i < n ? v[i] : 0;
    }
}

HIDE void glLightf(u32 light, u32 pname, float param)
{
    u32 *p = gput(G_Lightf, 3);

    p[0] = light; p[1] = pname; ((float *)p)[2] = param;
}

HIDE void glLightfv(u32 a, u32 b, const u32 *v)
{
    u32 *p = gput(G_Lightfv, 6), i, n = b == 0x1200 || b == 0x1201 || b == 0x1202 || b == 0x1203 || b == 0x1204 ? 4 : 1;

    p[0] = a; p[1] = b;
    for (i = 0; i < 4; i++) {
        p[2 + i] = i < n ? v[i] : 0;
    }
}

HIDE void glLighti(u32 light, u32 pname, u32 param)
{
    u32 *p = gput(G_Lighti, 3);

    p[0] = light; p[1] = pname; p[2] = param;
}

HIDE void glLightiv(u32 a, u32 b, const i32 *v)
{
    u32 *p = gput(G_Lightiv, 6), i, n = b == 0x1200 || b == 0x1201 || b == 0x1202 || b == 0x1203 || b == 0x1204 ? 4 : 1;

    p[0] = a; p[1] = b;
    for (i = 0; i < 4; i++) {
        p[2 + i] = i < n ? v[i] : 0;
    }
}

HIDE void glLineStipple(u32 factor, u32 pattern)
{
    u32 *p = gput(G_LineStipple, 2);

    p[0] = factor; p[1] = pattern;
}

HIDE void glLineWidth(float width)
{
    u32 *p = gput(G_LineWidth, 1);

    ((float *)p)[0] = width;
}

HIDE void glListBase(u32 base)
{
    u32 *p = gput(G_ListBase, 1);

    p[0] = base;
}

HIDE void glLoadIdentity(void)
{
    gput(G_LoadIdentity, 0);
}

HIDE void glLoadMatrixd(const double *m)
{
    u32 *p = gput(G_LoadMatrixf, 16), i;

    for (i = 0; i < 16; i++) {
        ((float *)p)[i] = m[i];
    }
}

HIDE void glLoadMatrixf(const float *m)
{
    u32 *p = gput(G_LoadMatrixf, 16);

    copy(p, m, 16);
}

HIDE void glLoadName(u32 name)
{
    u32 *p = gput(G_LoadName, 1);

    p[0] = name;
}

HIDE void glLoadTransposeMatrixd(const double *m)
{
    u32 *p = gput(G_LoadTransposeMatrixf, 16), i;

    for (i = 0; i < 16; i++) {
        ((float *)p)[i] = m[i];
    }
}

HIDE void glLoadTransposeMatrixf(const float *m)
{
    u32 *p = gput(G_LoadTransposeMatrixf, 16);

    copy(p, m, 16);
}

HIDE void glLogicOp(u32 opcode)
{
    u32 *p = gput(G_LogicOp, 1);

    p[0] = opcode;
}

HIDE void glMaterialf(u32 face, u32 pname, float param)
{
    u32 *p = gput(G_Materialf, 3);

    p[0] = face; p[1] = pname; ((float *)p)[2] = param;
}

HIDE void glMaterialfv(u32 a, u32 b, const u32 *v)
{
    u32 *p = gput(G_Materialfv, 6), i, n = b == 0x1200 || b == 0x1201 || b == 0x1202 || b == 0x1600 || b == 0x1602 || b == 0x1603 ? 4 : 1;

    p[0] = a; p[1] = b;
    for (i = 0; i < 4; i++) {
        p[2 + i] = i < n ? v[i] : 0;
    }
}

HIDE void glMateriali(u32 face, u32 pname, u32 param)
{
    u32 *p = gput(G_Materiali, 3);

    p[0] = face; p[1] = pname; p[2] = param;
}

HIDE void glMaterialiv(u32 a, u32 b, const i32 *v)
{
    u32 *p = gput(G_Materialiv, 6), i, n = b == 0x1200 || b == 0x1201 || b == 0x1202 || b == 0x1600 || b == 0x1602 || b == 0x1603 ? 4 : 1;

    p[0] = a; p[1] = b;
    for (i = 0; i < 4; i++) {
        p[2 + i] = i < n ? v[i] : 0;
    }
}

HIDE void glMatrixMode(u32 mode)
{
    u32 *p = gput(G_MatrixMode, 1);

    p[0] = mode;
}

HIDE void glMultMatrixd(const double *m)
{
    u32 *p = gput(G_MultMatrixf, 16), i;

    for (i = 0; i < 16; i++) {
        ((float *)p)[i] = m[i];
    }
}

HIDE void glMultMatrixf(const float *m)
{
    u32 *p = gput(G_MultMatrixf, 16);

    copy(p, m, 16);
}

HIDE void glMultTransposeMatrixd(const double *m)
{
    u32 *p = gput(G_MultTransposeMatrixf, 16), i;

    for (i = 0; i < 16; i++) {
        ((float *)p)[i] = m[i];
    }
}

HIDE void glMultTransposeMatrixf(const float *m)
{
    u32 *p = gput(G_MultTransposeMatrixf, 16);

    copy(p, m, 16);
}

HIDE void glMultiTexCoord1d(u32 target, double s)
{
    u32 *p = gput(G_MultiTexCoord1f, 2);

    p[0] = target; ((float *)p)[1] = s;
}

HIDE void glMultiTexCoord1dv(u32 target, const double *v)
{
    u32 *p = gput(G_MultiTexCoord1f, 2);

    p[0] = target; ((float *)p)[1] = v[0];
}

HIDE void glMultiTexCoord1f(u32 target, float s)
{
    u32 *p = gput(G_MultiTexCoord1f, 2);

    p[0] = target; ((float *)p)[1] = s;
}

HIDE void glMultiTexCoord1fv(u32 target, const float *v)
{
    u32 *p = gput(G_MultiTexCoord1f, 2);

    p[0] = target; p[1] = ((const u32 *)v)[0];
}

HIDE void glMultiTexCoord1i(u32 target, u32 s)
{
    u32 *p = gput(G_MultiTexCoord1i, 2);

    p[0] = target; p[1] = s;
}

HIDE void glMultiTexCoord1iv(u32 target, const i32 *v)
{
    u32 *p = gput(G_MultiTexCoord1i, 2);

    p[0] = target; p[1] = v[0];
}

HIDE void glMultiTexCoord1s(u32 target, u32 s)
{
    u32 *p = gput(G_MultiTexCoord1s, 2);

    p[0] = target; p[1] = s;
}

HIDE void glMultiTexCoord1sv(u32 target, const i16 *v)
{
    u32 *p = gput(G_MultiTexCoord1s, 2);

    p[0] = target; p[1] = v[0];
}

HIDE void glMultiTexCoord2d(u32 target, double s, double t)
{
    u32 *p = gput(G_MultiTexCoord2f, 3);

    p[0] = target; ((float *)p)[1] = s; ((float *)p)[2] = t;
}

HIDE void glMultiTexCoord2dv(u32 target, const double *v)
{
    u32 *p = gput(G_MultiTexCoord2f, 3);

    p[0] = target; ((float *)p)[1] = v[0]; ((float *)p)[2] = v[1];
}

HIDE void glMultiTexCoord2f(u32 target, float s, float t)
{
    u32 *p = gput(G_MultiTexCoord2f, 3);

    p[0] = target; ((float *)p)[1] = s; ((float *)p)[2] = t;
}

HIDE void glMultiTexCoord2fv(u32 target, const float *v)
{
    u32 *p = gput(G_MultiTexCoord2f, 3);

    p[0] = target; p[1] = ((const u32 *)v)[0]; p[2] = ((const u32 *)v)[1];
}

HIDE void glMultiTexCoord2i(u32 target, u32 s, u32 t)
{
    u32 *p = gput(G_MultiTexCoord2i, 3);

    p[0] = target; p[1] = s; p[2] = t;
}

HIDE void glMultiTexCoord2iv(u32 target, const i32 *v)
{
    u32 *p = gput(G_MultiTexCoord2i, 3);

    p[0] = target; p[1] = v[0]; p[2] = v[1];
}

HIDE void glMultiTexCoord2s(u32 target, u32 s, u32 t)
{
    u32 *p = gput(G_MultiTexCoord2s, 3);

    p[0] = target; p[1] = s; p[2] = t;
}

HIDE void glMultiTexCoord2sv(u32 target, const i16 *v)
{
    u32 *p = gput(G_MultiTexCoord2s, 3);

    p[0] = target; p[1] = v[0]; p[2] = v[1];
}

HIDE void glMultiTexCoord3d(u32 target, double s, double t, double r)
{
    u32 *p = gput(G_MultiTexCoord3f, 4);

    p[0] = target; ((float *)p)[1] = s; ((float *)p)[2] = t; ((float *)p)[3] = r;
}

HIDE void glMultiTexCoord3dv(u32 target, const double *v)
{
    u32 *p = gput(G_MultiTexCoord3f, 4);

    p[0] = target; ((float *)p)[1] = v[0]; ((float *)p)[2] = v[1]; ((float *)p)[3] = v[2];
}

HIDE void glMultiTexCoord3f(u32 target, float s, float t, float r)
{
    u32 *p = gput(G_MultiTexCoord3f, 4);

    p[0] = target; ((float *)p)[1] = s; ((float *)p)[2] = t; ((float *)p)[3] = r;
}

HIDE void glMultiTexCoord3fv(u32 target, const float *v)
{
    u32 *p = gput(G_MultiTexCoord3f, 4);

    p[0] = target; p[1] = ((const u32 *)v)[0]; p[2] = ((const u32 *)v)[1]; p[3] = ((const u32 *)v)[2];
}

HIDE void glMultiTexCoord3i(u32 target, u32 s, u32 t, u32 r)
{
    u32 *p = gput(G_MultiTexCoord3i, 4);

    p[0] = target; p[1] = s; p[2] = t; p[3] = r;
}

HIDE void glMultiTexCoord3iv(u32 target, const i32 *v)
{
    u32 *p = gput(G_MultiTexCoord3i, 4);

    p[0] = target; p[1] = v[0]; p[2] = v[1]; p[3] = v[2];
}

HIDE void glMultiTexCoord3s(u32 target, u32 s, u32 t, u32 r)
{
    u32 *p = gput(G_MultiTexCoord3s, 4);

    p[0] = target; p[1] = s; p[2] = t; p[3] = r;
}

HIDE void glMultiTexCoord3sv(u32 target, const i16 *v)
{
    u32 *p = gput(G_MultiTexCoord3s, 4);

    p[0] = target; p[1] = v[0]; p[2] = v[1]; p[3] = v[2];
}

HIDE void glMultiTexCoord4d(u32 target, double s, double t, double r, double q)
{
    u32 *p = gput(G_MultiTexCoord4f, 5);

    p[0] = target; ((float *)p)[1] = s; ((float *)p)[2] = t; ((float *)p)[3] = r; ((float *)p)[4] = q;
}

HIDE void glMultiTexCoord4dv(u32 target, const double *v)
{
    u32 *p = gput(G_MultiTexCoord4f, 5);

    p[0] = target; ((float *)p)[1] = v[0]; ((float *)p)[2] = v[1]; ((float *)p)[3] = v[2]; ((float *)p)[4] = v[3];
}

HIDE void glMultiTexCoord4f(u32 target, float s, float t, float r, float q)
{
    u32 *p = gput(G_MultiTexCoord4f, 5);

    p[0] = target; ((float *)p)[1] = s; ((float *)p)[2] = t; ((float *)p)[3] = r; ((float *)p)[4] = q;
}

HIDE void glMultiTexCoord4fv(u32 target, const float *v)
{
    u32 *p = gput(G_MultiTexCoord4f, 5);

    p[0] = target; p[1] = ((const u32 *)v)[0]; p[2] = ((const u32 *)v)[1]; p[3] = ((const u32 *)v)[2]; p[4] = ((const u32 *)v)[3];
}

HIDE void glMultiTexCoord4i(u32 target, u32 s, u32 t, u32 r, u32 q)
{
    u32 *p = gput(G_MultiTexCoord4i, 5);

    p[0] = target; p[1] = s; p[2] = t; p[3] = r; p[4] = q;
}

HIDE void glMultiTexCoord4iv(u32 target, const i32 *v)
{
    u32 *p = gput(G_MultiTexCoord4i, 5);

    p[0] = target; p[1] = v[0]; p[2] = v[1]; p[3] = v[2]; p[4] = v[3];
}

HIDE void glMultiTexCoord4s(u32 target, u32 s, u32 t, u32 r, u32 q)
{
    u32 *p = gput(G_MultiTexCoord4s, 5);

    p[0] = target; p[1] = s; p[2] = t; p[3] = r; p[4] = q;
}

HIDE void glMultiTexCoord4sv(u32 target, const i16 *v)
{
    u32 *p = gput(G_MultiTexCoord4s, 5);

    p[0] = target; p[1] = v[0]; p[2] = v[1]; p[3] = v[2]; p[4] = v[3];
}

HIDE void glNormal3b(u32 nx, u32 ny, u32 nz)
{
    u32 *p = gput(G_Normal3b, 3);

    p[0] = nx; p[1] = ny; p[2] = nz;
}

HIDE void glNormal3bv(const signed char *v)
{
    u32 *p = gput(G_Normal3b, 3);

    p[0] = v[0]; p[1] = v[1]; p[2] = v[2];
}

HIDE void glNormal3d(double nx, double ny, double nz)
{
    u32 *p = gput(G_Normal3f, 3);

    ((float *)p)[0] = nx; ((float *)p)[1] = ny; ((float *)p)[2] = nz;
}

HIDE void glNormal3dv(const double *v)
{
    u32 *p = gput(G_Normal3f, 3);

    ((float *)p)[0] = v[0]; ((float *)p)[1] = v[1]; ((float *)p)[2] = v[2];
}

HIDE void glNormal3f(float nx, float ny, float nz)
{
    u32 *p = gput(G_Normal3f, 3);

    ((float *)p)[0] = nx; ((float *)p)[1] = ny; ((float *)p)[2] = nz;
}

HIDE void glNormal3fv(const float *v)
{
    u32 *p = gput(G_Normal3f, 3);

    p[0] = ((const u32 *)v)[0]; p[1] = ((const u32 *)v)[1]; p[2] = ((const u32 *)v)[2];
}

HIDE void glNormal3i(u32 nx, u32 ny, u32 nz)
{
    u32 *p = gput(G_Normal3i, 3);

    p[0] = nx; p[1] = ny; p[2] = nz;
}

HIDE void glNormal3iv(const i32 *v)
{
    u32 *p = gput(G_Normal3i, 3);

    p[0] = v[0]; p[1] = v[1]; p[2] = v[2];
}

HIDE void glNormal3s(u32 nx, u32 ny, u32 nz)
{
    u32 *p = gput(G_Normal3s, 3);

    p[0] = nx; p[1] = ny; p[2] = nz;
}

HIDE void glNormal3sv(const i16 *v)
{
    u32 *p = gput(G_Normal3s, 3);

    p[0] = v[0]; p[1] = v[1]; p[2] = v[2];
}

HIDE void glOrtho(double left, double right, double bottom, double top, double near_val, double far_val)
{
    u32 *p = gput(G_Ortho, 6);

    ((float *)p)[0] = left; ((float *)p)[1] = right; ((float *)p)[2] = bottom; ((float *)p)[3] = top; ((float *)p)[4] = near_val; ((float *)p)[5] = far_val;
}

HIDE void glPassThrough(float token)
{
    u32 *p = gput(G_PassThrough, 1);

    ((float *)p)[0] = token;
}

HIDE void glPixelTransferf(u32 pname, float param)
{
    u32 *p = gput(G_PixelTransferf, 2);

    p[0] = pname; ((float *)p)[1] = param;
}

HIDE void glPixelTransferi(u32 pname, u32 param)
{
    u32 *p = gput(G_PixelTransferi, 2);

    p[0] = pname; p[1] = param;
}

HIDE void glPixelZoom(float xfactor, float yfactor)
{
    u32 *p = gput(G_PixelZoom, 2);

    ((float *)p)[0] = xfactor; ((float *)p)[1] = yfactor;
}

HIDE void glPointParameterf(u32 pname, float param)
{
    u32 *p = gput(G_PointParameterf, 2);

    p[0] = pname; ((float *)p)[1] = param;
}

HIDE void glPointParameterfv(u32 a, const u32 *v)
{
    u32 *p = gput(G_PointParameterfv, 5), i, n = a == 0x8129 ? 3 : 1;

    p[0] = a;
    for (i = 0; i < 4; i++) {
        p[1 + i] = i < n ? v[i] : 0;
    }
}

HIDE void glPointSize(float size)
{
    u32 *p = gput(G_PointSize, 1);

    ((float *)p)[0] = size;
}

HIDE void glPolygonMode(u32 face, u32 mode)
{
    u32 *p = gput(G_PolygonMode, 2);

    p[0] = face; p[1] = mode;
}

HIDE void glPolygonOffset(float factor, float units)
{
    u32 *p = gput(G_PolygonOffset, 2);

    ((float *)p)[0] = factor; ((float *)p)[1] = units;
}

HIDE void glPopAttrib(void)
{
    gput(G_PopAttrib, 0);
}

HIDE void glPopMatrix(void)
{
    gput(G_PopMatrix, 0);
}

HIDE void glPopName(void)
{
    gput(G_PopName, 0);
}

HIDE void glPushAttrib(u32 mask)
{
    u32 *p = gput(G_PushAttrib, 1);

    p[0] = mask;
}

HIDE void glPushMatrix(void)
{
    gput(G_PushMatrix, 0);
}

HIDE void glPushName(u32 name)
{
    u32 *p = gput(G_PushName, 1);

    p[0] = name;
}

HIDE void glRasterPos2d(double x, double y)
{
    u32 *p = gput(G_RasterPos2f, 2);

    ((float *)p)[0] = x; ((float *)p)[1] = y;
}

HIDE void glRasterPos2dv(const double *v)
{
    u32 *p = gput(G_RasterPos2f, 2);

    ((float *)p)[0] = v[0]; ((float *)p)[1] = v[1];
}

HIDE void glRasterPos2f(float x, float y)
{
    u32 *p = gput(G_RasterPos2f, 2);

    ((float *)p)[0] = x; ((float *)p)[1] = y;
}

HIDE void glRasterPos2fv(const float *v)
{
    u32 *p = gput(G_RasterPos2f, 2);

    p[0] = ((const u32 *)v)[0]; p[1] = ((const u32 *)v)[1];
}

HIDE void glRasterPos2i(u32 x, u32 y)
{
    u32 *p = gput(G_RasterPos2i, 2);

    p[0] = x; p[1] = y;
}

HIDE void glRasterPos2iv(const i32 *v)
{
    u32 *p = gput(G_RasterPos2i, 2);

    p[0] = v[0]; p[1] = v[1];
}

HIDE void glRasterPos2s(u32 x, u32 y)
{
    u32 *p = gput(G_RasterPos2s, 2);

    p[0] = x; p[1] = y;
}

HIDE void glRasterPos2sv(const i16 *v)
{
    u32 *p = gput(G_RasterPos2s, 2);

    p[0] = v[0]; p[1] = v[1];
}

HIDE void glRasterPos3d(double x, double y, double z)
{
    u32 *p = gput(G_RasterPos3f, 3);

    ((float *)p)[0] = x; ((float *)p)[1] = y; ((float *)p)[2] = z;
}

HIDE void glRasterPos3dv(const double *v)
{
    u32 *p = gput(G_RasterPos3f, 3);

    ((float *)p)[0] = v[0]; ((float *)p)[1] = v[1]; ((float *)p)[2] = v[2];
}

HIDE void glRasterPos3f(float x, float y, float z)
{
    u32 *p = gput(G_RasterPos3f, 3);

    ((float *)p)[0] = x; ((float *)p)[1] = y; ((float *)p)[2] = z;
}

HIDE void glRasterPos3fv(const float *v)
{
    u32 *p = gput(G_RasterPos3f, 3);

    p[0] = ((const u32 *)v)[0]; p[1] = ((const u32 *)v)[1]; p[2] = ((const u32 *)v)[2];
}

HIDE void glRasterPos3i(u32 x, u32 y, u32 z)
{
    u32 *p = gput(G_RasterPos3i, 3);

    p[0] = x; p[1] = y; p[2] = z;
}

HIDE void glRasterPos3iv(const i32 *v)
{
    u32 *p = gput(G_RasterPos3i, 3);

    p[0] = v[0]; p[1] = v[1]; p[2] = v[2];
}

HIDE void glRasterPos3s(u32 x, u32 y, u32 z)
{
    u32 *p = gput(G_RasterPos3s, 3);

    p[0] = x; p[1] = y; p[2] = z;
}

HIDE void glRasterPos3sv(const i16 *v)
{
    u32 *p = gput(G_RasterPos3s, 3);

    p[0] = v[0]; p[1] = v[1]; p[2] = v[2];
}

HIDE void glRasterPos4d(double x, double y, double z, double w)
{
    u32 *p = gput(G_RasterPos4f, 4);

    ((float *)p)[0] = x; ((float *)p)[1] = y; ((float *)p)[2] = z; ((float *)p)[3] = w;
}

HIDE void glRasterPos4dv(const double *v)
{
    u32 *p = gput(G_RasterPos4f, 4);

    ((float *)p)[0] = v[0]; ((float *)p)[1] = v[1]; ((float *)p)[2] = v[2]; ((float *)p)[3] = v[3];
}

HIDE void glRasterPos4f(float x, float y, float z, float w)
{
    u32 *p = gput(G_RasterPos4f, 4);

    ((float *)p)[0] = x; ((float *)p)[1] = y; ((float *)p)[2] = z; ((float *)p)[3] = w;
}

HIDE void glRasterPos4fv(const float *v)
{
    u32 *p = gput(G_RasterPos4f, 4);

    p[0] = ((const u32 *)v)[0]; p[1] = ((const u32 *)v)[1]; p[2] = ((const u32 *)v)[2]; p[3] = ((const u32 *)v)[3];
}

HIDE void glRasterPos4i(u32 x, u32 y, u32 z, u32 w)
{
    u32 *p = gput(G_RasterPos4i, 4);

    p[0] = x; p[1] = y; p[2] = z; p[3] = w;
}

HIDE void glRasterPos4iv(const i32 *v)
{
    u32 *p = gput(G_RasterPos4i, 4);

    p[0] = v[0]; p[1] = v[1]; p[2] = v[2]; p[3] = v[3];
}

HIDE void glRasterPos4s(u32 x, u32 y, u32 z, u32 w)
{
    u32 *p = gput(G_RasterPos4s, 4);

    p[0] = x; p[1] = y; p[2] = z; p[3] = w;
}

HIDE void glRasterPos4sv(const i16 *v)
{
    u32 *p = gput(G_RasterPos4s, 4);

    p[0] = v[0]; p[1] = v[1]; p[2] = v[2]; p[3] = v[3];
}

HIDE void glRectd(double x1, double y1, double x2, double y2)
{
    u32 *p = gput(G_Rectf, 4);

    ((float *)p)[0] = x1; ((float *)p)[1] = y1; ((float *)p)[2] = x2; ((float *)p)[3] = y2;
}

HIDE void glRectdv(const double *v, const double *w)
{
    u32 *p = gput(G_Rectf, 4);

    ((float *)p)[0] = v[0]; ((float *)p)[1] = v[1]; ((float *)p)[2] = w[0]; ((float *)p)[3] = w[1];
}

HIDE void glRectf(float x1, float y1, float x2, float y2)
{
    u32 *p = gput(G_Rectf, 4);

    ((float *)p)[0] = x1; ((float *)p)[1] = y1; ((float *)p)[2] = x2; ((float *)p)[3] = y2;
}

HIDE void glRectfv(const float *v, const float *w)
{
    u32 *p = gput(G_Rectf, 4);

    p[0] = ((const u32 *)v)[0]; p[1] = ((const u32 *)v)[1]; p[2] = ((const u32 *)w)[0]; p[3] = ((const u32 *)w)[1];
}

HIDE void glRecti(u32 x1, u32 y1, u32 x2, u32 y2)
{
    u32 *p = gput(G_Recti, 4);

    p[0] = x1; p[1] = y1; p[2] = x2; p[3] = y2;
}

HIDE void glRectiv(const i32 *v, const i32 *w)
{
    u32 *p = gput(G_Recti, 4);

    p[0] = v[0]; p[1] = v[1]; p[2] = w[0]; p[3] = w[1];
}

HIDE void glRects(u32 x1, u32 y1, u32 x2, u32 y2)
{
    u32 *p = gput(G_Rects, 4);

    p[0] = x1; p[1] = y1; p[2] = x2; p[3] = y2;
}

HIDE void glRectsv(const i16 *v, const i16 *w)
{
    u32 *p = gput(G_Rects, 4);

    p[0] = v[0]; p[1] = v[1]; p[2] = w[0]; p[3] = w[1];
}

HIDE void glRotated(double angle, double x, double y, double z)
{
    u32 *p = gput(G_Rotated, 4);

    ((float *)p)[0] = angle; ((float *)p)[1] = x; ((float *)p)[2] = y; ((float *)p)[3] = z;
}

HIDE void glRotatef(float angle, float x, float y, float z)
{
    u32 *p = gput(G_Rotatef, 4);

    ((float *)p)[0] = angle; ((float *)p)[1] = x; ((float *)p)[2] = y; ((float *)p)[3] = z;
}

HIDE void glSampleCoverage(u32 unused0, u32 invert, float value)
{
    u32 *p = gput(G_SampleCoverage, 2);

    ((float *)p)[0] = value; p[1] = invert;
}

HIDE void glScaled(double x, double y, double z)
{
    u32 *p = gput(G_Scaled, 3);

    ((float *)p)[0] = x; ((float *)p)[1] = y; ((float *)p)[2] = z;
}

HIDE void glScalef(float x, float y, float z)
{
    u32 *p = gput(G_Scalef, 3);

    ((float *)p)[0] = x; ((float *)p)[1] = y; ((float *)p)[2] = z;
}

HIDE void glScissor(u32 x, u32 y, u32 width, u32 height)
{
    u32 *p = gput(G_Scissor, 4);

    p[0] = x; p[1] = y; p[2] = width; p[3] = height;
}

HIDE void glSecondaryColor3b(u32 r, u32 g, u32 b)
{
    u32 *p = gput(G_SecondaryColor3b, 3);

    p[0] = r; p[1] = g; p[2] = b;
}

HIDE void glSecondaryColor3bv(const signed char *v)
{
    u32 *p = gput(G_SecondaryColor3b, 3);

    p[0] = v[0]; p[1] = v[1]; p[2] = v[2];
}

HIDE void glSecondaryColor3f(float r, float g, float b)
{
    u32 *p = gput(G_SecondaryColor3f, 3);

    ((float *)p)[0] = r; ((float *)p)[1] = g; ((float *)p)[2] = b;
}

HIDE void glSecondaryColor3fv(const float *v)
{
    u32 *p = gput(G_SecondaryColor3f, 3);

    p[0] = ((const u32 *)v)[0]; p[1] = ((const u32 *)v)[1]; p[2] = ((const u32 *)v)[2];
}

HIDE void glSecondaryColor3ub(u32 r, u32 g, u32 b)
{
    u32 *p = gput(G_SecondaryColor3ub, 3);

    p[0] = r; p[1] = g; p[2] = b;
}

HIDE void glSecondaryColor3ubv(const u8 *v)
{
    u32 *p = gput(G_SecondaryColor3ub, 3);

    p[0] = v[0]; p[1] = v[1]; p[2] = v[2];
}

HIDE void glShadeModel(u32 mode)
{
    u32 *p = gput(G_ShadeModel, 1);

    p[0] = mode;
}

HIDE void glStencilFunc(u32 func, u32 ref, u32 mask)
{
    u32 *p = gput(G_StencilFunc, 3);

    p[0] = func; p[1] = ref; p[2] = mask;
}

HIDE void glStencilMask(u32 mask)
{
    u32 *p = gput(G_StencilMask, 1);

    p[0] = mask;
}

HIDE void glStencilOp(u32 fail, u32 zfail, u32 zpass)
{
    u32 *p = gput(G_StencilOp, 3);

    p[0] = fail; p[1] = zfail; p[2] = zpass;
}

HIDE void glTexCoord1d(double s)
{
    u32 *p = gput(G_TexCoord1f, 1);

    ((float *)p)[0] = s;
}

HIDE void glTexCoord1dv(const double *v)
{
    u32 *p = gput(G_TexCoord1f, 1);

    ((float *)p)[0] = v[0];
}

HIDE void glTexCoord1f(float s)
{
    u32 *p = gput(G_TexCoord1f, 1);

    ((float *)p)[0] = s;
}

HIDE void glTexCoord1fv(const float *v)
{
    u32 *p = gput(G_TexCoord1f, 1);

    p[0] = ((const u32 *)v)[0];
}

HIDE void glTexCoord1i(u32 s)
{
    u32 *p = gput(G_TexCoord1i, 1);

    p[0] = s;
}

HIDE void glTexCoord1iv(const i32 *v)
{
    u32 *p = gput(G_TexCoord1i, 1);

    p[0] = v[0];
}

HIDE void glTexCoord1s(u32 s)
{
    u32 *p = gput(G_TexCoord1s, 1);

    p[0] = s;
}

HIDE void glTexCoord1sv(const i16 *v)
{
    u32 *p = gput(G_TexCoord1s, 1);

    p[0] = v[0];
}

HIDE void glTexCoord2d(double s, double t)
{
    u32 *p = gput(G_TexCoord2f, 2);

    ((float *)p)[0] = s; ((float *)p)[1] = t;
}

HIDE void glTexCoord2dv(const double *v)
{
    u32 *p = gput(G_TexCoord2f, 2);

    ((float *)p)[0] = v[0]; ((float *)p)[1] = v[1];
}

HIDE void glTexCoord2f(float s, float t)
{
    u32 *p = gput(G_TexCoord2f, 2);

    ((float *)p)[0] = s; ((float *)p)[1] = t;
}

HIDE void glTexCoord2fv(const float *v)
{
    u32 *p = gput(G_TexCoord2f, 2);

    p[0] = ((const u32 *)v)[0]; p[1] = ((const u32 *)v)[1];
}

HIDE void glTexCoord2i(u32 s, u32 t)
{
    u32 *p = gput(G_TexCoord2i, 2);

    p[0] = s; p[1] = t;
}

HIDE void glTexCoord2iv(const i32 *v)
{
    u32 *p = gput(G_TexCoord2i, 2);

    p[0] = v[0]; p[1] = v[1];
}

HIDE void glTexCoord2s(u32 s, u32 t)
{
    u32 *p = gput(G_TexCoord2s, 2);

    p[0] = s; p[1] = t;
}

HIDE void glTexCoord2sv(const i16 *v)
{
    u32 *p = gput(G_TexCoord2s, 2);

    p[0] = v[0]; p[1] = v[1];
}

HIDE void glTexCoord3d(double s, double t, double r)
{
    u32 *p = gput(G_TexCoord3f, 3);

    ((float *)p)[0] = s; ((float *)p)[1] = t; ((float *)p)[2] = r;
}

HIDE void glTexCoord3dv(const double *v)
{
    u32 *p = gput(G_TexCoord3f, 3);

    ((float *)p)[0] = v[0]; ((float *)p)[1] = v[1]; ((float *)p)[2] = v[2];
}

HIDE void glTexCoord3f(float s, float t, float r)
{
    u32 *p = gput(G_TexCoord3f, 3);

    ((float *)p)[0] = s; ((float *)p)[1] = t; ((float *)p)[2] = r;
}

HIDE void glTexCoord3fv(const float *v)
{
    u32 *p = gput(G_TexCoord3f, 3);

    p[0] = ((const u32 *)v)[0]; p[1] = ((const u32 *)v)[1]; p[2] = ((const u32 *)v)[2];
}

HIDE void glTexCoord3i(u32 s, u32 t, u32 r)
{
    u32 *p = gput(G_TexCoord3i, 3);

    p[0] = s; p[1] = t; p[2] = r;
}

HIDE void glTexCoord3iv(const i32 *v)
{
    u32 *p = gput(G_TexCoord3i, 3);

    p[0] = v[0]; p[1] = v[1]; p[2] = v[2];
}

HIDE void glTexCoord3s(u32 s, u32 t, u32 r)
{
    u32 *p = gput(G_TexCoord3s, 3);

    p[0] = s; p[1] = t; p[2] = r;
}

HIDE void glTexCoord3sv(const i16 *v)
{
    u32 *p = gput(G_TexCoord3s, 3);

    p[0] = v[0]; p[1] = v[1]; p[2] = v[2];
}

HIDE void glTexCoord4d(double s, double t, double r, double q)
{
    u32 *p = gput(G_TexCoord4f, 4);

    ((float *)p)[0] = s; ((float *)p)[1] = t; ((float *)p)[2] = r; ((float *)p)[3] = q;
}

HIDE void glTexCoord4dv(const double *v)
{
    u32 *p = gput(G_TexCoord4f, 4);

    ((float *)p)[0] = v[0]; ((float *)p)[1] = v[1]; ((float *)p)[2] = v[2]; ((float *)p)[3] = v[3];
}

HIDE void glTexCoord4f(float s, float t, float r, float q)
{
    u32 *p = gput(G_TexCoord4f, 4);

    ((float *)p)[0] = s; ((float *)p)[1] = t; ((float *)p)[2] = r; ((float *)p)[3] = q;
}

HIDE void glTexCoord4fv(const float *v)
{
    u32 *p = gput(G_TexCoord4f, 4);

    p[0] = ((const u32 *)v)[0]; p[1] = ((const u32 *)v)[1]; p[2] = ((const u32 *)v)[2]; p[3] = ((const u32 *)v)[3];
}

HIDE void glTexCoord4i(u32 s, u32 t, u32 r, u32 q)
{
    u32 *p = gput(G_TexCoord4i, 4);

    p[0] = s; p[1] = t; p[2] = r; p[3] = q;
}

HIDE void glTexCoord4iv(const i32 *v)
{
    u32 *p = gput(G_TexCoord4i, 4);

    p[0] = v[0]; p[1] = v[1]; p[2] = v[2]; p[3] = v[3];
}

HIDE void glTexCoord4s(u32 s, u32 t, u32 r, u32 q)
{
    u32 *p = gput(G_TexCoord4s, 4);

    p[0] = s; p[1] = t; p[2] = r; p[3] = q;
}

HIDE void glTexCoord4sv(const i16 *v)
{
    u32 *p = gput(G_TexCoord4s, 4);

    p[0] = v[0]; p[1] = v[1]; p[2] = v[2]; p[3] = v[3];
}

HIDE void glTexEnvf(u32 target, u32 pname, float param)
{
    u32 *p = gput(G_TexEnvf, 3);

    p[0] = target; p[1] = pname; ((float *)p)[2] = param;
}

HIDE void glTexEnvfv(u32 a, u32 b, const u32 *v)
{
    u32 *p = gput(G_TexEnvfv, 6), i, n = b == 0x2201 ? 4 : 1;

    p[0] = a; p[1] = b;
    for (i = 0; i < 4; i++) {
        p[2 + i] = i < n ? v[i] : 0;
    }
}

HIDE void glTexEnvi(u32 target, u32 pname, u32 param)
{
    u32 *p = gput(G_TexEnvi, 3);

    p[0] = target; p[1] = pname; p[2] = param;
}

HIDE void glTexEnviv(u32 a, u32 b, const i32 *v)
{
    u32 *p = gput(G_TexEnviv, 6), i, n = b == 0x2201 ? 4 : 1;

    p[0] = a; p[1] = b;
    for (i = 0; i < 4; i++) {
        p[2 + i] = i < n ? v[i] : 0;
    }
}

HIDE void glTexGend(u32 coord, u32 pname, double param)
{
    u32 *p = gput(G_TexGend, 3);

    p[0] = coord; p[1] = pname; ((float *)p)[2] = param;
}

HIDE void glTexGendv(u32 a, u32 b, const double *v)
{
    u32 *p = gput(G_TexGenfv, 6), i, n = b == 0x2501 || b == 0x2502 ? 4 : 1;

    p[0] = a; p[1] = b;
    for (i = 0; i < 4; i++) {
        ((float *)p)[2 + i] = i < n ? v[i] : 0;
    }
}

HIDE void glTexGenf(u32 coord, u32 pname, float param)
{
    u32 *p = gput(G_TexGenf, 3);

    p[0] = coord; p[1] = pname; ((float *)p)[2] = param;
}

HIDE void glTexGenfv(u32 a, u32 b, const u32 *v)
{
    u32 *p = gput(G_TexGenfv, 6), i, n = b == 0x2501 || b == 0x2502 ? 4 : 1;

    p[0] = a; p[1] = b;
    for (i = 0; i < 4; i++) {
        p[2 + i] = i < n ? v[i] : 0;
    }
}

HIDE void glTexGeni(u32 coord, u32 pname, u32 param)
{
    u32 *p = gput(G_TexGeni, 3);

    p[0] = coord; p[1] = pname; p[2] = param;
}

HIDE void glTexGeniv(u32 a, u32 b, const i32 *v)
{
    u32 *p = gput(G_TexGeniv, 6), i, n = b == 0x2501 || b == 0x2502 ? 4 : 1;

    p[0] = a; p[1] = b;
    for (i = 0; i < 4; i++) {
        p[2 + i] = i < n ? v[i] : 0;
    }
}

HIDE void glTexParameterf(u32 target, u32 pname, float param)
{
    u32 *p = gput(G_TexParameterf, 3);

    p[0] = target; p[1] = pname; ((float *)p)[2] = param;
}

HIDE void glTexParameterfv(u32 a, u32 b, const u32 *v)
{
    u32 *p = gput(G_TexParameterfv, 6), i, n = b == 0x1004 ? 4 : 1;

    p[0] = a; p[1] = b;
    for (i = 0; i < 4; i++) {
        p[2 + i] = i < n ? v[i] : 0;
    }
}

HIDE void glTexParameteri(u32 target, u32 pname, u32 param)
{
    u32 *p = gput(G_TexParameteri, 3);

    p[0] = target; p[1] = pname; p[2] = param;
}

HIDE void glTexParameteriv(u32 a, u32 b, const i32 *v)
{
    u32 *p = gput(G_TexParameteriv, 6), i, n = b == 0x1004 ? 4 : 1;

    p[0] = a; p[1] = b;
    for (i = 0; i < 4; i++) {
        p[2 + i] = i < n ? v[i] : 0;
    }
}

HIDE void glTranslated(double x, double y, double z)
{
    u32 *p = gput(G_Translated, 3);

    ((float *)p)[0] = x; ((float *)p)[1] = y; ((float *)p)[2] = z;
}

HIDE void glTranslatef(float x, float y, float z)
{
    u32 *p = gput(G_Translatef, 3);

    ((float *)p)[0] = x; ((float *)p)[1] = y; ((float *)p)[2] = z;
}

HIDE void glVertex2d(double x, double y)
{
    u32 *p = gput(G_Vertex2f, 2);

    ((float *)p)[0] = x; ((float *)p)[1] = y;
}

HIDE void glVertex2dv(const double *v)
{
    u32 *p = gput(G_Vertex2f, 2);

    ((float *)p)[0] = v[0]; ((float *)p)[1] = v[1];
}

HIDE void glVertex2f(float x, float y)
{
    u32 *p = gput(G_Vertex2f, 2);

    ((float *)p)[0] = x; ((float *)p)[1] = y;
}

HIDE void glVertex2fv(const float *v)
{
    u32 *p = gput(G_Vertex2f, 2);

    p[0] = ((const u32 *)v)[0]; p[1] = ((const u32 *)v)[1];
}

HIDE void glVertex2i(u32 x, u32 y)
{
    u32 *p = gput(G_Vertex2i, 2);

    p[0] = x; p[1] = y;
}

HIDE void glVertex2iv(const i32 *v)
{
    u32 *p = gput(G_Vertex2i, 2);

    p[0] = v[0]; p[1] = v[1];
}

HIDE void glVertex2s(u32 x, u32 y)
{
    u32 *p = gput(G_Vertex2s, 2);

    p[0] = x; p[1] = y;
}

HIDE void glVertex2sv(const i16 *v)
{
    u32 *p = gput(G_Vertex2s, 2);

    p[0] = v[0]; p[1] = v[1];
}

HIDE void glVertex3d(double x, double y, double z)
{
    u32 *p = gput(G_Vertex3f, 3);

    ((float *)p)[0] = x; ((float *)p)[1] = y; ((float *)p)[2] = z;
}

HIDE void glVertex3dv(const double *v)
{
    u32 *p = gput(G_Vertex3f, 3);

    ((float *)p)[0] = v[0]; ((float *)p)[1] = v[1]; ((float *)p)[2] = v[2];
}

HIDE void glVertex3f(float x, float y, float z)
{
    u32 *p = gput(G_Vertex3f, 3);

    ((float *)p)[0] = x; ((float *)p)[1] = y; ((float *)p)[2] = z;
}

HIDE void glVertex3fv(const float *v)
{
    u32 *p = gput(G_Vertex3f, 3);

    p[0] = ((const u32 *)v)[0]; p[1] = ((const u32 *)v)[1]; p[2] = ((const u32 *)v)[2];
}

HIDE void glVertex3i(u32 x, u32 y, u32 z)
{
    u32 *p = gput(G_Vertex3i, 3);

    p[0] = x; p[1] = y; p[2] = z;
}

HIDE void glVertex3iv(const i32 *v)
{
    u32 *p = gput(G_Vertex3i, 3);

    p[0] = v[0]; p[1] = v[1]; p[2] = v[2];
}

HIDE void glVertex3s(u32 x, u32 y, u32 z)
{
    u32 *p = gput(G_Vertex3s, 3);

    p[0] = x; p[1] = y; p[2] = z;
}

HIDE void glVertex3sv(const i16 *v)
{
    u32 *p = gput(G_Vertex3s, 3);

    p[0] = v[0]; p[1] = v[1]; p[2] = v[2];
}

HIDE void glVertex4d(double x, double y, double z, double w)
{
    u32 *p = gput(G_Vertex4f, 4);

    ((float *)p)[0] = x; ((float *)p)[1] = y; ((float *)p)[2] = z; ((float *)p)[3] = w;
}

HIDE void glVertex4dv(const double *v)
{
    u32 *p = gput(G_Vertex4f, 4);

    ((float *)p)[0] = v[0]; ((float *)p)[1] = v[1]; ((float *)p)[2] = v[2]; ((float *)p)[3] = v[3];
}

HIDE void glVertex4f(float x, float y, float z, float w)
{
    u32 *p = gput(G_Vertex4f, 4);

    ((float *)p)[0] = x; ((float *)p)[1] = y; ((float *)p)[2] = z; ((float *)p)[3] = w;
}

HIDE void glVertex4fv(const float *v)
{
    u32 *p = gput(G_Vertex4f, 4);

    p[0] = ((const u32 *)v)[0]; p[1] = ((const u32 *)v)[1]; p[2] = ((const u32 *)v)[2]; p[3] = ((const u32 *)v)[3];
}

HIDE void glVertex4i(u32 x, u32 y, u32 z, u32 w)
{
    u32 *p = gput(G_Vertex4i, 4);

    p[0] = x; p[1] = y; p[2] = z; p[3] = w;
}

HIDE void glVertex4iv(const i32 *v)
{
    u32 *p = gput(G_Vertex4i, 4);

    p[0] = v[0]; p[1] = v[1]; p[2] = v[2]; p[3] = v[3];
}

HIDE void glVertex4s(u32 x, u32 y, u32 z, u32 w)
{
    u32 *p = gput(G_Vertex4s, 4);

    p[0] = x; p[1] = y; p[2] = z; p[3] = w;
}

HIDE void glVertex4sv(const i16 *v)
{
    u32 *p = gput(G_Vertex4s, 4);

    p[0] = v[0]; p[1] = v[1]; p[2] = v[2]; p[3] = v[3];
}

HIDE void glViewport(u32 x, u32 y, u32 width, u32 height)
{
    u32 *p = gput(G_Viewport, 4);

    p[0] = x; p[1] = y; p[2] = width; p[3] = height;
}

HIDE void not_done(void)
{
}

#define EXPORTS \
    EXPORT(glAccum, glAccum) \
    EXPORT(glActiveTexture, glActiveTexture) \
    EXPORT(glAlphaFunc, glAlphaFunc) \
    EXPORT(glBegin, glBegin) \
    EXPORT(glBlendColor, glBlendColor) \
    EXPORT(glBlendEquation, glBlendEquation) \
    EXPORT(glBlendEquationSeparateATI, glBlendEquationSeparateATI) \
    EXPORT(glBlendFunc, glBlendFunc) \
    EXPORT(glBlendFuncSeparate, glBlendFuncSeparate) \
    EXPORT(glCallList, glCallList) \
    EXPORT(glClear, glClear) \
    EXPORT(glClearAccum, glClearAccum) \
    EXPORT(glClearColor, glClearColor) \
    EXPORT(glClearDepth, glClearDepth) \
    EXPORT(glClearIndex, glClearIndex) \
    EXPORT(glClearStencil, glClearStencil) \
    EXPORT(glClipPlane, glClipPlane) \
    EXPORT(glColor3b, glColor3b) \
    EXPORT(glColor3bv, glColor3bv) \
    EXPORT(glColor3d, glColor3d) \
    EXPORT(glColor3dv, glColor3dv) \
    EXPORT(glColor3f, glColor3f) \
    EXPORT(glColor3fv, glColor3fv) \
    EXPORT(glColor3i, glColor3i) \
    EXPORT(glColor3iv, glColor3iv) \
    EXPORT(glColor3s, glColor3s) \
    EXPORT(glColor3sv, glColor3sv) \
    EXPORT(glColor3ub, glColor3ub) \
    EXPORT(glColor3ubv, glColor3ubv) \
    EXPORT(glColor3ui, glColor3ui) \
    EXPORT(glColor3uiv, glColor3uiv) \
    EXPORT(glColor3us, glColor3us) \
    EXPORT(glColor3usv, glColor3usv) \
    EXPORT(glColor4b, glColor4b) \
    EXPORT(glColor4bv, glColor4bv) \
    EXPORT(glColor4d, glColor4d) \
    EXPORT(glColor4dv, glColor4dv) \
    EXPORT(glColor4f, glColor4f) \
    EXPORT(glColor4fv, glColor4fv) \
    EXPORT(glColor4i, glColor4i) \
    EXPORT(glColor4iv, glColor4iv) \
    EXPORT(glColor4s, glColor4s) \
    EXPORT(glColor4sv, glColor4sv) \
    EXPORT(glColor4ub, glColor4ub) \
    EXPORT(glColor4ubv, glColor4ubv) \
    EXPORT(glColor4ui, glColor4ui) \
    EXPORT(glColor4uiv, glColor4uiv) \
    EXPORT(glColor4us, glColor4us) \
    EXPORT(glColor4usv, glColor4usv) \
    EXPORT(glColorMask, glColorMask) \
    EXPORT(glColorMaterial, glColorMaterial) \
    EXPORT(glCopyPixels, glCopyPixels) \
    EXPORT(glCopyTexImage1D, glCopyTexImage1D) \
    EXPORT(glCopyTexImage2D, glCopyTexImage2D) \
    EXPORT(glCopyTexSubImage1D, glCopyTexSubImage1D) \
    EXPORT(glCopyTexSubImage2D, glCopyTexSubImage2D) \
    EXPORT(glCullFace, glCullFace) \
    EXPORT(glDepthFunc, glDepthFunc) \
    EXPORT(glDepthMask, glDepthMask) \
    EXPORT(glDepthRange, glDepthRange) \
    EXPORT(glDisable, glDisable) \
    EXPORT(glEdgeFlag, glEdgeFlag) \
    EXPORT(glEnable, glEnable) \
    EXPORT(glEnd, glEnd) \
    EXPORT(glEndList, glEndList) \
    EXPORT(glFogCoordd, glFogCoordd) \
    EXPORT(glFogCoorddv, glFogCoorddv) \
    EXPORT(glFogCoordf, glFogCoordf) \
    EXPORT(glFogCoordfv, glFogCoordfv) \
    EXPORT(glFogf, glFogf) \
    EXPORT(glFogfv, glFogfv) \
    EXPORT(glFogi, glFogi) \
    EXPORT(glFogiv, glFogiv) \
    EXPORT(glFrontFace, glFrontFace) \
    EXPORT(glFrustum, glFrustum) \
    EXPORT(glHint, glHint) \
    EXPORT(glIndexMask, glIndexMask) \
    EXPORT(glInitNames, glInitNames) \
    EXPORT(glLightModelf, glLightModelf) \
    EXPORT(glLightModelfv, glLightModelfv) \
    EXPORT(glLightModeli, glLightModeli) \
    EXPORT(glLightModeliv, glLightModeliv) \
    EXPORT(glLightf, glLightf) \
    EXPORT(glLightfv, glLightfv) \
    EXPORT(glLighti, glLighti) \
    EXPORT(glLightiv, glLightiv) \
    EXPORT(glLineStipple, glLineStipple) \
    EXPORT(glLineWidth, glLineWidth) \
    EXPORT(glListBase, glListBase) \
    EXPORT(glLoadIdentity, glLoadIdentity) \
    EXPORT(glLoadMatrixd, glLoadMatrixd) \
    EXPORT(glLoadMatrixf, glLoadMatrixf) \
    EXPORT(glLoadName, glLoadName) \
    EXPORT(glLoadTransposeMatrixd, glLoadTransposeMatrixd) \
    EXPORT(glLoadTransposeMatrixf, glLoadTransposeMatrixf) \
    EXPORT(glLogicOp, glLogicOp) \
    EXPORT(glMaterialf, glMaterialf) \
    EXPORT(glMaterialfv, glMaterialfv) \
    EXPORT(glMateriali, glMateriali) \
    EXPORT(glMaterialiv, glMaterialiv) \
    EXPORT(glMatrixMode, glMatrixMode) \
    EXPORT(glMultMatrixd, glMultMatrixd) \
    EXPORT(glMultMatrixf, glMultMatrixf) \
    EXPORT(glMultTransposeMatrixd, glMultTransposeMatrixd) \
    EXPORT(glMultTransposeMatrixf, glMultTransposeMatrixf) \
    EXPORT(glMultiTexCoord1d, glMultiTexCoord1d) \
    EXPORT(glMultiTexCoord1dv, glMultiTexCoord1dv) \
    EXPORT(glMultiTexCoord1f, glMultiTexCoord1f) \
    EXPORT(glMultiTexCoord1fv, glMultiTexCoord1fv) \
    EXPORT(glMultiTexCoord1i, glMultiTexCoord1i) \
    EXPORT(glMultiTexCoord1iv, glMultiTexCoord1iv) \
    EXPORT(glMultiTexCoord1s, glMultiTexCoord1s) \
    EXPORT(glMultiTexCoord1sv, glMultiTexCoord1sv) \
    EXPORT(glMultiTexCoord2d, glMultiTexCoord2d) \
    EXPORT(glMultiTexCoord2dv, glMultiTexCoord2dv) \
    EXPORT(glMultiTexCoord2f, glMultiTexCoord2f) \
    EXPORT(glMultiTexCoord2fv, glMultiTexCoord2fv) \
    EXPORT(glMultiTexCoord2i, glMultiTexCoord2i) \
    EXPORT(glMultiTexCoord2iv, glMultiTexCoord2iv) \
    EXPORT(glMultiTexCoord2s, glMultiTexCoord2s) \
    EXPORT(glMultiTexCoord2sv, glMultiTexCoord2sv) \
    EXPORT(glMultiTexCoord3d, glMultiTexCoord3d) \
    EXPORT(glMultiTexCoord3dv, glMultiTexCoord3dv) \
    EXPORT(glMultiTexCoord3f, glMultiTexCoord3f) \
    EXPORT(glMultiTexCoord3fv, glMultiTexCoord3fv) \
    EXPORT(glMultiTexCoord3i, glMultiTexCoord3i) \
    EXPORT(glMultiTexCoord3iv, glMultiTexCoord3iv) \
    EXPORT(glMultiTexCoord3s, glMultiTexCoord3s) \
    EXPORT(glMultiTexCoord3sv, glMultiTexCoord3sv) \
    EXPORT(glMultiTexCoord4d, glMultiTexCoord4d) \
    EXPORT(glMultiTexCoord4dv, glMultiTexCoord4dv) \
    EXPORT(glMultiTexCoord4f, glMultiTexCoord4f) \
    EXPORT(glMultiTexCoord4fv, glMultiTexCoord4fv) \
    EXPORT(glMultiTexCoord4i, glMultiTexCoord4i) \
    EXPORT(glMultiTexCoord4iv, glMultiTexCoord4iv) \
    EXPORT(glMultiTexCoord4s, glMultiTexCoord4s) \
    EXPORT(glMultiTexCoord4sv, glMultiTexCoord4sv) \
    EXPORT(glNormal3b, glNormal3b) \
    EXPORT(glNormal3bv, glNormal3bv) \
    EXPORT(glNormal3d, glNormal3d) \
    EXPORT(glNormal3dv, glNormal3dv) \
    EXPORT(glNormal3f, glNormal3f) \
    EXPORT(glNormal3fv, glNormal3fv) \
    EXPORT(glNormal3i, glNormal3i) \
    EXPORT(glNormal3iv, glNormal3iv) \
    EXPORT(glNormal3s, glNormal3s) \
    EXPORT(glNormal3sv, glNormal3sv) \
    EXPORT(glOrtho, glOrtho) \
    EXPORT(glPassThrough, glPassThrough) \
    EXPORT(glPixelTransferf, glPixelTransferf) \
    EXPORT(glPixelTransferi, glPixelTransferi) \
    EXPORT(glPixelZoom, glPixelZoom) \
    EXPORT(glPointParameterf, glPointParameterf) \
    EXPORT(glPointParameterfv, glPointParameterfv) \
    EXPORT(glPointSize, glPointSize) \
    EXPORT(glPolygonMode, glPolygonMode) \
    EXPORT(glPolygonOffset, glPolygonOffset) \
    EXPORT(glPopAttrib, glPopAttrib) \
    EXPORT(glPopMatrix, glPopMatrix) \
    EXPORT(glPopName, glPopName) \
    EXPORT(glPushAttrib, glPushAttrib) \
    EXPORT(glPushMatrix, glPushMatrix) \
    EXPORT(glPushName, glPushName) \
    EXPORT(glRasterPos2d, glRasterPos2d) \
    EXPORT(glRasterPos2dv, glRasterPos2dv) \
    EXPORT(glRasterPos2f, glRasterPos2f) \
    EXPORT(glRasterPos2fv, glRasterPos2fv) \
    EXPORT(glRasterPos2i, glRasterPos2i) \
    EXPORT(glRasterPos2iv, glRasterPos2iv) \
    EXPORT(glRasterPos2s, glRasterPos2s) \
    EXPORT(glRasterPos2sv, glRasterPos2sv) \
    EXPORT(glRasterPos3d, glRasterPos3d) \
    EXPORT(glRasterPos3dv, glRasterPos3dv) \
    EXPORT(glRasterPos3f, glRasterPos3f) \
    EXPORT(glRasterPos3fv, glRasterPos3fv) \
    EXPORT(glRasterPos3i, glRasterPos3i) \
    EXPORT(glRasterPos3iv, glRasterPos3iv) \
    EXPORT(glRasterPos3s, glRasterPos3s) \
    EXPORT(glRasterPos3sv, glRasterPos3sv) \
    EXPORT(glRasterPos4d, glRasterPos4d) \
    EXPORT(glRasterPos4dv, glRasterPos4dv) \
    EXPORT(glRasterPos4f, glRasterPos4f) \
    EXPORT(glRasterPos4fv, glRasterPos4fv) \
    EXPORT(glRasterPos4i, glRasterPos4i) \
    EXPORT(glRasterPos4iv, glRasterPos4iv) \
    EXPORT(glRasterPos4s, glRasterPos4s) \
    EXPORT(glRasterPos4sv, glRasterPos4sv) \
    EXPORT(glRectd, glRectd) \
    EXPORT(glRectdv, glRectdv) \
    EXPORT(glRectf, glRectf) \
    EXPORT(glRectfv, glRectfv) \
    EXPORT(glRecti, glRecti) \
    EXPORT(glRectiv, glRectiv) \
    EXPORT(glRects, glRects) \
    EXPORT(glRectsv, glRectsv) \
    EXPORT(glRotated, glRotated) \
    EXPORT(glRotatef, glRotatef) \
    EXPORT(glSampleCoverage, glSampleCoverage) \
    EXPORT(glScaled, glScaled) \
    EXPORT(glScalef, glScalef) \
    EXPORT(glScissor, glScissor) \
    EXPORT(glSecondaryColor3b, glSecondaryColor3b) \
    EXPORT(glSecondaryColor3bv, glSecondaryColor3bv) \
    EXPORT(glSecondaryColor3f, glSecondaryColor3f) \
    EXPORT(glSecondaryColor3fv, glSecondaryColor3fv) \
    EXPORT(glSecondaryColor3ub, glSecondaryColor3ub) \
    EXPORT(glSecondaryColor3ubv, glSecondaryColor3ubv) \
    EXPORT(glShadeModel, glShadeModel) \
    EXPORT(glStencilFunc, glStencilFunc) \
    EXPORT(glStencilMask, glStencilMask) \
    EXPORT(glStencilOp, glStencilOp) \
    EXPORT(glTexCoord1d, glTexCoord1d) \
    EXPORT(glTexCoord1dv, glTexCoord1dv) \
    EXPORT(glTexCoord1f, glTexCoord1f) \
    EXPORT(glTexCoord1fv, glTexCoord1fv) \
    EXPORT(glTexCoord1i, glTexCoord1i) \
    EXPORT(glTexCoord1iv, glTexCoord1iv) \
    EXPORT(glTexCoord1s, glTexCoord1s) \
    EXPORT(glTexCoord1sv, glTexCoord1sv) \
    EXPORT(glTexCoord2d, glTexCoord2d) \
    EXPORT(glTexCoord2dv, glTexCoord2dv) \
    EXPORT(glTexCoord2f, glTexCoord2f) \
    EXPORT(glTexCoord2fv, glTexCoord2fv) \
    EXPORT(glTexCoord2i, glTexCoord2i) \
    EXPORT(glTexCoord2iv, glTexCoord2iv) \
    EXPORT(glTexCoord2s, glTexCoord2s) \
    EXPORT(glTexCoord2sv, glTexCoord2sv) \
    EXPORT(glTexCoord3d, glTexCoord3d) \
    EXPORT(glTexCoord3dv, glTexCoord3dv) \
    EXPORT(glTexCoord3f, glTexCoord3f) \
    EXPORT(glTexCoord3fv, glTexCoord3fv) \
    EXPORT(glTexCoord3i, glTexCoord3i) \
    EXPORT(glTexCoord3iv, glTexCoord3iv) \
    EXPORT(glTexCoord3s, glTexCoord3s) \
    EXPORT(glTexCoord3sv, glTexCoord3sv) \
    EXPORT(glTexCoord4d, glTexCoord4d) \
    EXPORT(glTexCoord4dv, glTexCoord4dv) \
    EXPORT(glTexCoord4f, glTexCoord4f) \
    EXPORT(glTexCoord4fv, glTexCoord4fv) \
    EXPORT(glTexCoord4i, glTexCoord4i) \
    EXPORT(glTexCoord4iv, glTexCoord4iv) \
    EXPORT(glTexCoord4s, glTexCoord4s) \
    EXPORT(glTexCoord4sv, glTexCoord4sv) \
    EXPORT(glTexEnvf, glTexEnvf) \
    EXPORT(glTexEnvfv, glTexEnvfv) \
    EXPORT(glTexEnvi, glTexEnvi) \
    EXPORT(glTexEnviv, glTexEnviv) \
    EXPORT(glTexGend, glTexGend) \
    EXPORT(glTexGendv, glTexGendv) \
    EXPORT(glTexGenf, glTexGenf) \
    EXPORT(glTexGenfv, glTexGenfv) \
    EXPORT(glTexGeni, glTexGeni) \
    EXPORT(glTexGeniv, glTexGeniv) \
    EXPORT(glTexParameterf, glTexParameterf) \
    EXPORT(glTexParameterfv, glTexParameterfv) \
    EXPORT(glTexParameteri, glTexParameteri) \
    EXPORT(glTexParameteriv, glTexParameteriv) \
    EXPORT(glTranslated, glTranslated) \
    EXPORT(glTranslatef, glTranslatef) \
    EXPORT(glVertex2d, glVertex2d) \
    EXPORT(glVertex2dv, glVertex2dv) \
    EXPORT(glVertex2f, glVertex2f) \
    EXPORT(glVertex2fv, glVertex2fv) \
    EXPORT(glVertex2i, glVertex2i) \
    EXPORT(glVertex2iv, glVertex2iv) \
    EXPORT(glVertex2s, glVertex2s) \
    EXPORT(glVertex2sv, glVertex2sv) \
    EXPORT(glVertex3d, glVertex3d) \
    EXPORT(glVertex3dv, glVertex3dv) \
    EXPORT(glVertex3f, glVertex3f) \
    EXPORT(glVertex3fv, glVertex3fv) \
    EXPORT(glVertex3i, glVertex3i) \
    EXPORT(glVertex3iv, glVertex3iv) \
    EXPORT(glVertex3s, glVertex3s) \
    EXPORT(glVertex3sv, glVertex3sv) \
    EXPORT(glVertex4d, glVertex4d) \
    EXPORT(glVertex4dv, glVertex4dv) \
    EXPORT(glVertex4f, glVertex4f) \
    EXPORT(glVertex4fv, glVertex4fv) \
    EXPORT(glVertex4i, glVertex4i) \
    EXPORT(glVertex4iv, glVertex4iv) \
    EXPORT(glVertex4s, glVertex4s) \
    EXPORT(glVertex4sv, glVertex4sv) \
    EXPORT(glViewport, glViewport) \
    EXPORT(glAreTexturesResident, glAreTexturesResident) \
    EXPORT(glArrayElement, glArrayElement) \
    EXPORT(glBindTexture, glBindTexture) \
    EXPORT(glBitmap, glBitmap) \
    EXPORT(glCallLists, glCallLists) \
    EXPORT(glClientActiveTexture, glClientActiveTexture) \
    EXPORT(glColorPointer, glColorPointer) \
    EXPORT(glCompressedTexImage2D, glCompressedTexImage2D) \
    EXPORT(glCompressedTexSubImage2D, glCompressedTexSubImage2D) \
    EXPORT(glDeleteLists, glDeleteLists) \
    EXPORT(glDeleteTextures, glDeleteTextures) \
    EXPORT(glDisableClientState, glDisableClientState) \
    EXPORT(glDrawArrays, glDrawArrays) \
    EXPORT(glDrawBuffer, glDrawBuffer) \
    EXPORT(glDrawElements, glDrawElements) \
    EXPORT(glDrawPixels, glDrawPixels) \
    EXPORT(glDrawRangeElements, glDrawRangeElements) \
    EXPORT(glEdgeFlagv, glEdgeFlagv) \
    EXPORT(glEnableClientState, glEnableClientState) \
    EXPORT(glFinish, glFinish) \
    EXPORT(glFlush, glFlush) \
    EXPORT(glGenLists, glGenLists) \
    EXPORT(glGenTextures, glGenTextures) \
    EXPORT(glGetBooleanv, glGetBooleanv) \
    EXPORT(glGetDoublev, glGetDoublev) \
    EXPORT(glGetError, glGetError) \
    EXPORT(glGetFloatv, glGetFloatv) \
    EXPORT(glGetIntegerv, glGetIntegerv) \
    EXPORT(glGetLightfv, glGetLightfv) \
    EXPORT(glGetLightiv, glGetLightiv) \
    EXPORT(glGetMaterialfv, glGetMaterialfv) \
    EXPORT(glGetMaterialiv, glGetMaterialiv) \
    EXPORT(glGetPointerv, glGetPointerv) \
    EXPORT(glGetString, glGetString) \
    EXPORT(glGetTexEnvfv, glGetTexEnvfv) \
    EXPORT(glGetTexEnviv, glGetTexEnviv) \
    EXPORT(glGetTexImage, glGetTexImage) \
    EXPORT(glGetTexLevelParameterfv, glGetTexLevelParameterfv) \
    EXPORT(glGetTexLevelParameteriv, glGetTexLevelParameteriv) \
    EXPORT(glGetTexParameterfv, glGetTexParameterfv) \
    EXPORT(glGetTexParameteriv, glGetTexParameteriv) \
    EXPORT(glInterleavedArrays, glInterleavedArrays) \
    EXPORT(glIsEnabled, glIsEnabled) \
    EXPORT(glIsList, glIsList) \
    EXPORT(glIsTexture, glIsTexture) \
    EXPORT(glLockArraysEXT, glLockArraysEXT) \
    EXPORT(glNewList, glNewList) \
    EXPORT(glNormalPointer, glNormalPointer) \
    EXPORT(glPixelMapfv, glPixelMapfv) \
    EXPORT(glPixelStoref, glPixelStoref) \
    EXPORT(glPixelStorei, glPixelStorei) \
    EXPORT(glPolygonStipple, glPolygonStipple) \
    EXPORT(glPopClientAttrib, glPopClientAttrib) \
    EXPORT(glPushClientAttrib, glPushClientAttrib) \
    EXPORT(glReadBuffer, glReadBuffer) \
    EXPORT(glReadPixels, glReadPixels) \
    EXPORT(glRenderMode, glRenderMode) \
    EXPORT(glTexCoordPointer, glTexCoordPointer) \
    EXPORT(glTexImage1D, glTexImage1D) \
    EXPORT(glTexImage2D, glTexImage2D) \
    EXPORT(glTexImage3D, glTexImage3D) \
    EXPORT(glTexSubImage1D, glTexSubImage1D) \
    EXPORT(glTexSubImage2D, glTexSubImage2D) \
    EXPORT(glTexSubImage3D, glTexSubImage3D) \
    EXPORT(glUnlockArraysEXT, glUnlockArraysEXT) \
    EXPORT(glVertexPointer, glVertexPointer) \
    EXPORT(glActiveTextureARB, glActiveTexture) \
    EXPORT(glBlendColorEXT, glBlendColor) \
    EXPORT(glBlendEquationEXT, glBlendEquation) \
    EXPORT(glClientActiveTextureARB, glClientActiveTexture) \
    EXPORT(glCompressedTexImage1DARB, not_done) \
    EXPORT(glCompressedTexImage2DARB, glCompressedTexImage2D) \
    EXPORT(glCompressedTexImage3DARB, not_done) \
    EXPORT(glCompressedTexSubImage1DARB, not_done) \
    EXPORT(glCompressedTexSubImage2DARB, glCompressedTexSubImage2D) \
    EXPORT(glCompressedTexSubImage3DARB, not_done) \
    EXPORT(glDrawRangeElementsEXT, glDrawRangeElements) \
    EXPORT(glFogCoorddEXT, glFogCoordd) \
    EXPORT(glFogCoorddvEXT, glFogCoorddv) \
    EXPORT(glFogCoordfEXT, glFogCoordf) \
    EXPORT(glFogCoordfvEXT, glFogCoordfv) \
    EXPORT(glGetCompressedTexImageARB, not_done) \
    EXPORT(glLoadTransposeMatrixdARB, glLoadTransposeMatrixd) \
    EXPORT(glLoadTransposeMatrixfARB, glLoadTransposeMatrixf) \
    EXPORT(glMultTransposeMatrixdARB, glMultTransposeMatrixd) \
    EXPORT(glMultTransposeMatrixfARB, glMultTransposeMatrixf) \
    EXPORT(glMultiTexCoord1dARB, glMultiTexCoord1d) \
    EXPORT(glMultiTexCoord1dvARB, glMultiTexCoord1dv) \
    EXPORT(glMultiTexCoord1fARB, glMultiTexCoord1f) \
    EXPORT(glMultiTexCoord1fvARB, glMultiTexCoord1fv) \
    EXPORT(glMultiTexCoord1iARB, glMultiTexCoord1i) \
    EXPORT(glMultiTexCoord1ivARB, glMultiTexCoord1iv) \
    EXPORT(glMultiTexCoord1sARB, glMultiTexCoord1s) \
    EXPORT(glMultiTexCoord1svARB, glMultiTexCoord1sv) \
    EXPORT(glMultiTexCoord2dARB, glMultiTexCoord2d) \
    EXPORT(glMultiTexCoord2dvARB, glMultiTexCoord2dv) \
    EXPORT(glMultiTexCoord2fARB, glMultiTexCoord2f) \
    EXPORT(glMultiTexCoord2fvARB, glMultiTexCoord2fv) \
    EXPORT(glMultiTexCoord2iARB, glMultiTexCoord2i) \
    EXPORT(glMultiTexCoord2ivARB, glMultiTexCoord2iv) \
    EXPORT(glMultiTexCoord2sARB, glMultiTexCoord2s) \
    EXPORT(glMultiTexCoord2svARB, glMultiTexCoord2sv) \
    EXPORT(glMultiTexCoord3dARB, glMultiTexCoord3d) \
    EXPORT(glMultiTexCoord3dvARB, glMultiTexCoord3dv) \
    EXPORT(glMultiTexCoord3fARB, glMultiTexCoord3f) \
    EXPORT(glMultiTexCoord3fvARB, glMultiTexCoord3fv) \
    EXPORT(glMultiTexCoord3iARB, glMultiTexCoord3i) \
    EXPORT(glMultiTexCoord3ivARB, glMultiTexCoord3iv) \
    EXPORT(glMultiTexCoord3sARB, glMultiTexCoord3s) \
    EXPORT(glMultiTexCoord3svARB, glMultiTexCoord3sv) \
    EXPORT(glMultiTexCoord4dARB, glMultiTexCoord4d) \
    EXPORT(glMultiTexCoord4dvARB, glMultiTexCoord4dv) \
    EXPORT(glMultiTexCoord4fARB, glMultiTexCoord4f) \
    EXPORT(glMultiTexCoord4fvARB, glMultiTexCoord4fv) \
    EXPORT(glMultiTexCoord4iARB, glMultiTexCoord4i) \
    EXPORT(glMultiTexCoord4ivARB, glMultiTexCoord4iv) \
    EXPORT(glMultiTexCoord4sARB, glMultiTexCoord4s) \
    EXPORT(glMultiTexCoord4svARB, glMultiTexCoord4sv) \
    EXPORT(glPointParameterfARB, glPointParameterf) \
    EXPORT(glPointParameterfEXT, glPointParameterf) \
    EXPORT(glPointParameterfvARB, glPointParameterfv) \
    EXPORT(glPointParameterfvEXT, glPointParameterfv) \
    EXPORT(glSampleCoverageARB, glSampleCoverage) \
    EXPORT(glSecondaryColor3bEXT, glSecondaryColor3b) \
    EXPORT(glSecondaryColor3bvEXT, glSecondaryColor3bv) \
    EXPORT(glSecondaryColor3dEXT, not_done) \
    EXPORT(glSecondaryColor3dvEXT, not_done) \
    EXPORT(glSecondaryColor3fEXT, glSecondaryColor3f) \
    EXPORT(glSecondaryColor3fvEXT, glSecondaryColor3fv) \
    EXPORT(glSecondaryColor3iEXT, not_done) \
    EXPORT(glSecondaryColor3ivEXT, not_done) \
    EXPORT(glSecondaryColor3sEXT, not_done) \
    EXPORT(glSecondaryColor3svEXT, not_done) \
    EXPORT(glSecondaryColor3ubEXT, glSecondaryColor3ub) \
    EXPORT(glSecondaryColor3ubvEXT, glSecondaryColor3ubv) \
    EXPORT(glSecondaryColor3uiEXT, not_done) \
    EXPORT(glSecondaryColor3uivEXT, not_done) \
    EXPORT(glSecondaryColor3usEXT, not_done) \
    EXPORT(glSecondaryColor3usvEXT, not_done) \
    EXPORT(glSecondaryColorPointerEXT, not_done) \
    EXPORT(glColorSubTable, not_done) \
    EXPORT(glColorTable, not_done) \
    EXPORT(glColorTableParameterfv, not_done) \
    EXPORT(glColorTableParameteriv, not_done) \
    EXPORT(glCompressedTexImage1D, not_done) \
    EXPORT(glCompressedTexImage3D, not_done) \
    EXPORT(glCompressedTexSubImage1D, not_done) \
    EXPORT(glCompressedTexSubImage3D, not_done) \
    EXPORT(glConvolutionFilter1D, not_done) \
    EXPORT(glConvolutionFilter2D, not_done) \
    EXPORT(glConvolutionParameterf, not_done) \
    EXPORT(glConvolutionParameterfv, not_done) \
    EXPORT(glConvolutionParameteri, not_done) \
    EXPORT(glConvolutionParameteriv, not_done) \
    EXPORT(glCopyColorSubTable, not_done) \
    EXPORT(glCopyColorTable, not_done) \
    EXPORT(glCopyConvolutionFilter1D, not_done) \
    EXPORT(glCopyConvolutionFilter2D, not_done) \
    EXPORT(glCopyTexSubImage3D, not_done) \
    EXPORT(glEGLImageTargetRenderbufferStorageOES, not_done) \
    EXPORT(glEGLImageTargetTexture2DOES, not_done) \
    EXPORT(glEdgeFlagPointer, not_done) \
    EXPORT(glEvalCoord1d, not_done) \
    EXPORT(glEvalCoord1dv, not_done) \
    EXPORT(glEvalCoord1f, not_done) \
    EXPORT(glEvalCoord1fv, not_done) \
    EXPORT(glEvalCoord2d, not_done) \
    EXPORT(glEvalCoord2dv, not_done) \
    EXPORT(glEvalCoord2f, not_done) \
    EXPORT(glEvalCoord2fv, not_done) \
    EXPORT(glEvalMesh1, not_done) \
    EXPORT(glEvalMesh2, not_done) \
    EXPORT(glEvalPoint1, not_done) \
    EXPORT(glEvalPoint2, not_done) \
    EXPORT(glFeedbackBuffer, not_done) \
    EXPORT(glGetClipPlane, not_done) \
    EXPORT(glGetColorTable, not_done) \
    EXPORT(glGetColorTableParameterfv, not_done) \
    EXPORT(glGetColorTableParameteriv, not_done) \
    EXPORT(glGetCompressedTexImage, not_done) \
    EXPORT(glGetConvolutionFilter, not_done) \
    EXPORT(glGetConvolutionParameterfv, not_done) \
    EXPORT(glGetConvolutionParameteriv, not_done) \
    EXPORT(glGetHistogram, not_done) \
    EXPORT(glGetHistogramParameterfv, not_done) \
    EXPORT(glGetHistogramParameteriv, not_done) \
    EXPORT(glGetMapdv, not_done) \
    EXPORT(glGetMapfv, not_done) \
    EXPORT(glGetMapiv, not_done) \
    EXPORT(glGetMinmax, not_done) \
    EXPORT(glGetMinmaxParameterfv, not_done) \
    EXPORT(glGetMinmaxParameteriv, not_done) \
    EXPORT(glGetPixelMapfv, not_done) \
    EXPORT(glGetPixelMapuiv, not_done) \
    EXPORT(glGetPixelMapusv, not_done) \
    EXPORT(glGetPolygonStipple, not_done) \
    EXPORT(glGetSeparableFilter, not_done) \
    EXPORT(glGetTexGendv, not_done) \
    EXPORT(glGetTexGenfv, not_done) \
    EXPORT(glGetTexGeniv, not_done) \
    EXPORT(glHistogram, not_done) \
    EXPORT(glIndexPointer, not_done) \
    EXPORT(glIndexd, not_done) \
    EXPORT(glIndexdv, not_done) \
    EXPORT(glIndexf, not_done) \
    EXPORT(glIndexfv, not_done) \
    EXPORT(glIndexi, not_done) \
    EXPORT(glIndexiv, not_done) \
    EXPORT(glIndexs, not_done) \
    EXPORT(glIndexsv, not_done) \
    EXPORT(glIndexub, not_done) \
    EXPORT(glIndexubv, not_done) \
    EXPORT(glMap1d, not_done) \
    EXPORT(glMap1f, not_done) \
    EXPORT(glMap2d, not_done) \
    EXPORT(glMap2f, not_done) \
    EXPORT(glMapGrid1d, not_done) \
    EXPORT(glMapGrid1f, not_done) \
    EXPORT(glMapGrid2d, not_done) \
    EXPORT(glMapGrid2f, not_done) \
    EXPORT(glMinmax, not_done) \
    EXPORT(glPixelMapuiv, not_done) \
    EXPORT(glPixelMapusv, not_done) \
    EXPORT(glPrioritizeTextures, not_done) \
    EXPORT(glResetHistogram, not_done) \
    EXPORT(glResetMinmax, not_done) \
    EXPORT(glSelectBuffer, not_done) \
    EXPORT(glSeparableFilter2D, not_done) \

#endif

/* OpenGL 1.1, in alphabetical order, as in the table that begins Apple's AGLContext */
#define DISPATCH \
    DISPATCHED(glAccum) \
    DISPATCHED(glAlphaFunc) \
    DISPATCHED(glAreTexturesResident) \
    DISPATCHED(glArrayElement) \
    DISPATCHED(glBegin) \
    DISPATCHED(glBindTexture) \
    DISPATCHED(glBitmap) \
    DISPATCHED(glBlendFunc) \
    DISPATCHED(glCallList) \
    DISPATCHED(glCallLists) \
    DISPATCHED(glClear) \
    DISPATCHED(glClearAccum) \
    DISPATCHED(glClearColor) \
    DISPATCHED(glClearDepth) \
    DISPATCHED(glClearIndex) \
    DISPATCHED(glClearStencil) \
    DISPATCHED(glClipPlane) \
    DISPATCHED(glColor3b) \
    DISPATCHED(glColor3bv) \
    DISPATCHED(glColor3d) \
    DISPATCHED(glColor3dv) \
    DISPATCHED(glColor3f) \
    DISPATCHED(glColor3fv) \
    DISPATCHED(glColor3i) \
    DISPATCHED(glColor3iv) \
    DISPATCHED(glColor3s) \
    DISPATCHED(glColor3sv) \
    DISPATCHED(glColor3ub) \
    DISPATCHED(glColor3ubv) \
    DISPATCHED(glColor3ui) \
    DISPATCHED(glColor3uiv) \
    DISPATCHED(glColor3us) \
    DISPATCHED(glColor3usv) \
    DISPATCHED(glColor4b) \
    DISPATCHED(glColor4bv) \
    DISPATCHED(glColor4d) \
    DISPATCHED(glColor4dv) \
    DISPATCHED(glColor4f) \
    DISPATCHED(glColor4fv) \
    DISPATCHED(glColor4i) \
    DISPATCHED(glColor4iv) \
    DISPATCHED(glColor4s) \
    DISPATCHED(glColor4sv) \
    DISPATCHED(glColor4ub) \
    DISPATCHED(glColor4ubv) \
    DISPATCHED(glColor4ui) \
    DISPATCHED(glColor4uiv) \
    DISPATCHED(glColor4us) \
    DISPATCHED(glColor4usv) \
    DISPATCHED(glColorMask) \
    DISPATCHED(glColorMaterial) \
    DISPATCHED(glColorPointer) \
    DISPATCHED(glCopyPixels) \
    DISPATCHED(glCopyTexImage1D) \
    DISPATCHED(glCopyTexImage2D) \
    DISPATCHED(glCopyTexSubImage1D) \
    DISPATCHED(glCopyTexSubImage2D) \
    DISPATCHED(glCullFace) \
    DISPATCHED(glDeleteLists) \
    DISPATCHED(glDeleteTextures) \
    DISPATCHED(glDepthFunc) \
    DISPATCHED(glDepthMask) \
    DISPATCHED(glDepthRange) \
    DISPATCHED(glDisable) \
    DISPATCHED(glDisableClientState) \
    DISPATCHED(glDrawArrays) \
    DISPATCHED(glDrawBuffer) \
    DISPATCHED(glDrawElements) \
    DISPATCHED(glDrawPixels) \
    DISPATCHED(glEdgeFlag) \
    DISPATCHED(not_done) \
    DISPATCHED(glEdgeFlagv) \
    DISPATCHED(glEnable) \
    DISPATCHED(glEnableClientState) \
    DISPATCHED(glEnd) \
    DISPATCHED(glEndList) \
    DISPATCHED(not_done) \
    DISPATCHED(not_done) \
    DISPATCHED(not_done) \
    DISPATCHED(not_done) \
    DISPATCHED(not_done) \
    DISPATCHED(not_done) \
    DISPATCHED(not_done) \
    DISPATCHED(not_done) \
    DISPATCHED(not_done) \
    DISPATCHED(not_done) \
    DISPATCHED(not_done) \
    DISPATCHED(not_done) \
    DISPATCHED(not_done) \
    DISPATCHED(glFinish) \
    DISPATCHED(glFlush) \
    DISPATCHED(glFogf) \
    DISPATCHED(glFogfv) \
    DISPATCHED(glFogi) \
    DISPATCHED(glFogiv) \
    DISPATCHED(glFrontFace) \
    DISPATCHED(glFrustum) \
    DISPATCHED(glGenLists) \
    DISPATCHED(glGenTextures) \
    DISPATCHED(glGetBooleanv) \
    DISPATCHED(not_done) \
    DISPATCHED(glGetDoublev) \
    DISPATCHED(glGetError) \
    DISPATCHED(glGetFloatv) \
    DISPATCHED(glGetIntegerv) \
    DISPATCHED(glGetLightfv) \
    DISPATCHED(glGetLightiv) \
    DISPATCHED(not_done) \
    DISPATCHED(not_done) \
    DISPATCHED(not_done) \
    DISPATCHED(glGetMaterialfv) \
    DISPATCHED(glGetMaterialiv) \
    DISPATCHED(not_done) \
    DISPATCHED(not_done) \
    DISPATCHED(not_done) \
    DISPATCHED(glGetPointerv) \
    DISPATCHED(not_done) \
    DISPATCHED(glGetString) \
    DISPATCHED(glGetTexEnvfv) \
    DISPATCHED(glGetTexEnviv) \
    DISPATCHED(not_done) \
    DISPATCHED(not_done) \
    DISPATCHED(not_done) \
    DISPATCHED(glGetTexImage) \
    DISPATCHED(glGetTexLevelParameterfv) \
    DISPATCHED(glGetTexLevelParameteriv) \
    DISPATCHED(glGetTexParameterfv) \
    DISPATCHED(glGetTexParameteriv) \
    DISPATCHED(glHint) \
    DISPATCHED(glIndexMask) \
    DISPATCHED(not_done) \
    DISPATCHED(not_done) \
    DISPATCHED(not_done) \
    DISPATCHED(not_done) \
    DISPATCHED(not_done) \
    DISPATCHED(not_done) \
    DISPATCHED(not_done) \
    DISPATCHED(not_done) \
    DISPATCHED(not_done) \
    DISPATCHED(not_done) \
    DISPATCHED(not_done) \
    DISPATCHED(glInitNames) \
    DISPATCHED(glInterleavedArrays) \
    DISPATCHED(glIsEnabled) \
    DISPATCHED(glIsList) \
    DISPATCHED(glIsTexture) \
    DISPATCHED(glLightModelf) \
    DISPATCHED(glLightModelfv) \
    DISPATCHED(glLightModeli) \
    DISPATCHED(glLightModeliv) \
    DISPATCHED(glLightf) \
    DISPATCHED(glLightfv) \
    DISPATCHED(glLighti) \
    DISPATCHED(glLightiv) \
    DISPATCHED(glLineStipple) \
    DISPATCHED(glLineWidth) \
    DISPATCHED(glListBase) \
    DISPATCHED(glLoadIdentity) \
    DISPATCHED(glLoadMatrixd) \
    DISPATCHED(glLoadMatrixf) \
    DISPATCHED(glLoadName) \
    DISPATCHED(glLogicOp) \
    DISPATCHED(not_done) \
    DISPATCHED(not_done) \
    DISPATCHED(not_done) \
    DISPATCHED(not_done) \
    DISPATCHED(not_done) \
    DISPATCHED(not_done) \
    DISPATCHED(not_done) \
    DISPATCHED(not_done) \
    DISPATCHED(glMaterialf) \
    DISPATCHED(glMaterialfv) \
    DISPATCHED(glMateriali) \
    DISPATCHED(glMaterialiv) \
    DISPATCHED(glMatrixMode) \
    DISPATCHED(glMultMatrixd) \
    DISPATCHED(glMultMatrixf) \
    DISPATCHED(glNewList) \
    DISPATCHED(glNormal3b) \
    DISPATCHED(glNormal3bv) \
    DISPATCHED(glNormal3d) \
    DISPATCHED(glNormal3dv) \
    DISPATCHED(glNormal3f) \
    DISPATCHED(glNormal3fv) \
    DISPATCHED(glNormal3i) \
    DISPATCHED(glNormal3iv) \
    DISPATCHED(glNormal3s) \
    DISPATCHED(glNormal3sv) \
    DISPATCHED(glNormalPointer) \
    DISPATCHED(glOrtho) \
    DISPATCHED(glPassThrough) \
    DISPATCHED(glPixelMapfv) \
    DISPATCHED(not_done) \
    DISPATCHED(not_done) \
    DISPATCHED(glPixelStoref) \
    DISPATCHED(glPixelStorei) \
    DISPATCHED(glPixelTransferf) \
    DISPATCHED(glPixelTransferi) \
    DISPATCHED(glPixelZoom) \
    DISPATCHED(glPointSize) \
    DISPATCHED(glPolygonMode) \
    DISPATCHED(glPolygonOffset) \
    DISPATCHED(glPolygonStipple) \
    DISPATCHED(glPopAttrib) \
    DISPATCHED(glPopClientAttrib) \
    DISPATCHED(glPopMatrix) \
    DISPATCHED(glPopName) \
    DISPATCHED(not_done) \
    DISPATCHED(glPushAttrib) \
    DISPATCHED(glPushClientAttrib) \
    DISPATCHED(glPushMatrix) \
    DISPATCHED(glPushName) \
    DISPATCHED(glRasterPos2d) \
    DISPATCHED(glRasterPos2dv) \
    DISPATCHED(glRasterPos2f) \
    DISPATCHED(glRasterPos2fv) \
    DISPATCHED(glRasterPos2i) \
    DISPATCHED(glRasterPos2iv) \
    DISPATCHED(glRasterPos2s) \
    DISPATCHED(glRasterPos2sv) \
    DISPATCHED(glRasterPos3d) \
    DISPATCHED(glRasterPos3dv) \
    DISPATCHED(glRasterPos3f) \
    DISPATCHED(glRasterPos3fv) \
    DISPATCHED(glRasterPos3i) \
    DISPATCHED(glRasterPos3iv) \
    DISPATCHED(glRasterPos3s) \
    DISPATCHED(glRasterPos3sv) \
    DISPATCHED(glRasterPos4d) \
    DISPATCHED(glRasterPos4dv) \
    DISPATCHED(glRasterPos4f) \
    DISPATCHED(glRasterPos4fv) \
    DISPATCHED(glRasterPos4i) \
    DISPATCHED(glRasterPos4iv) \
    DISPATCHED(glRasterPos4s) \
    DISPATCHED(glRasterPos4sv) \
    DISPATCHED(glReadBuffer) \
    DISPATCHED(glReadPixels) \
    DISPATCHED(glRectd) \
    DISPATCHED(glRectdv) \
    DISPATCHED(glRectf) \
    DISPATCHED(glRectfv) \
    DISPATCHED(glRecti) \
    DISPATCHED(glRectiv) \
    DISPATCHED(glRects) \
    DISPATCHED(glRectsv) \
    DISPATCHED(glRenderMode) \
    DISPATCHED(glRotated) \
    DISPATCHED(glRotatef) \
    DISPATCHED(glScaled) \
    DISPATCHED(glScalef) \
    DISPATCHED(glScissor) \
    DISPATCHED(not_done) \
    DISPATCHED(glShadeModel) \
    DISPATCHED(glStencilFunc) \
    DISPATCHED(glStencilMask) \
    DISPATCHED(glStencilOp) \
    DISPATCHED(glTexCoord1d) \
    DISPATCHED(glTexCoord1dv) \
    DISPATCHED(glTexCoord1f) \
    DISPATCHED(glTexCoord1fv) \
    DISPATCHED(glTexCoord1i) \
    DISPATCHED(glTexCoord1iv) \
    DISPATCHED(glTexCoord1s) \
    DISPATCHED(glTexCoord1sv) \
    DISPATCHED(glTexCoord2d) \
    DISPATCHED(glTexCoord2dv) \
    DISPATCHED(glTexCoord2f) \
    DISPATCHED(glTexCoord2fv) \
    DISPATCHED(glTexCoord2i) \
    DISPATCHED(glTexCoord2iv) \
    DISPATCHED(glTexCoord2s) \
    DISPATCHED(glTexCoord2sv) \
    DISPATCHED(glTexCoord3d) \
    DISPATCHED(glTexCoord3dv) \
    DISPATCHED(glTexCoord3f) \
    DISPATCHED(glTexCoord3fv) \
    DISPATCHED(glTexCoord3i) \
    DISPATCHED(glTexCoord3iv) \
    DISPATCHED(glTexCoord3s) \
    DISPATCHED(glTexCoord3sv) \
    DISPATCHED(glTexCoord4d) \
    DISPATCHED(glTexCoord4dv) \
    DISPATCHED(glTexCoord4f) \
    DISPATCHED(glTexCoord4fv) \
    DISPATCHED(glTexCoord4i) \
    DISPATCHED(glTexCoord4iv) \
    DISPATCHED(glTexCoord4s) \
    DISPATCHED(glTexCoord4sv) \
    DISPATCHED(glTexCoordPointer) \
    DISPATCHED(glTexEnvf) \
    DISPATCHED(glTexEnvfv) \
    DISPATCHED(glTexEnvi) \
    DISPATCHED(glTexEnviv) \
    DISPATCHED(glTexGend) \
    DISPATCHED(glTexGendv) \
    DISPATCHED(glTexGenf) \
    DISPATCHED(glTexGenfv) \
    DISPATCHED(glTexGeni) \
    DISPATCHED(glTexGeniv) \
    DISPATCHED(glTexImage1D) \
    DISPATCHED(glTexImage2D) \
    DISPATCHED(glTexParameterf) \
    DISPATCHED(glTexParameterfv) \
    DISPATCHED(glTexParameteri) \
    DISPATCHED(glTexParameteriv) \
    DISPATCHED(glTexSubImage1D) \
    DISPATCHED(glTexSubImage2D) \
    DISPATCHED(glTranslated) \
    DISPATCHED(glTranslatef) \
    DISPATCHED(glVertex2d) \
    DISPATCHED(glVertex2dv) \
    DISPATCHED(glVertex2f) \
    DISPATCHED(glVertex2fv) \
    DISPATCHED(glVertex2i) \
    DISPATCHED(glVertex2iv) \
    DISPATCHED(glVertex2s) \
    DISPATCHED(glVertex2sv) \
    DISPATCHED(glVertex3d) \
    DISPATCHED(glVertex3dv) \
    DISPATCHED(glVertex3f) \
    DISPATCHED(glVertex3fv) \
    DISPATCHED(glVertex3i) \
    DISPATCHED(glVertex3iv) \
    DISPATCHED(glVertex3s) \
    DISPATCHED(glVertex3sv) \
    DISPATCHED(glVertex4d) \
    DISPATCHED(glVertex4dv) \
    DISPATCHED(glVertex4f) \
    DISPATCHED(glVertex4fv) \
    DISPATCHED(glVertex4i) \
    DISPATCHED(glVertex4iv) \
    DISPATCHED(glVertex4s) \
    DISPATCHED(glVertex4sv) \
    DISPATCHED(glVertexPointer) \
    DISPATCHED(glViewport) \

