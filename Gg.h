/*
** ゲームグラフィックス特論用補助プログラム
**

  Copyright (c) 2011 Kohe Tokoi. All Rights Reserved.
 
  Permission is hereby granted, free of charge,  to any person obtaining a copy 
  of this software and associated documentation files (the "Software"), to deal 
  in the Software without restriction,  including without limitation the rights 
  to use, copy,  modify, merge,  publish, distribute,  sublicense,  and/or sell 
  copies or substantial portions of the Software.
  
  The above  copyright notice  and this permission notice  shall be included in 
  all copies or substantial portions of the Software.
  
  THE SOFTWARE  IS PROVIDED "AS IS",  WITHOUT WARRANTY OF ANY KIND,  EXPRESS OR 
  IMPLIED,  INCLUDING  BUT  NOT LIMITED  TO THE WARRANTIES  OF MERCHANTABILITY, 
  FITNESS  FOR  A PARTICULAR PURPOSE  AND NONINFRINGEMENT.  IN  NO EVENT  SHALL 
  KOHE TOKOI  BE LIABLE FOR ANY CLAIM,  DAMAGES OR OTHER LIABILITY,  WHETHER IN 
  AN ACTION  OF CONTRACT,  TORT  OR  OTHERWISE,  ARISING  FROM,  OUT OF  OR  IN 
  CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

**
*/

#ifndef __GG_H__
#define __GG_H__

#include <cstring>
#include <cmath>

#if defined(WIN32)
#  pragma warning(disable:4996)
//#  pragma comment(linker, "/subsystem:\"windows\" /entry:\"mainCRTStartup\"")
#  pragma comment(lib, "glew32.lib")
#  include "glew.h"
#  include "wglew.h"
#  include "glut.h"
#elif defined(X11)
#  define GL_GLEXT_PROTOTYPES
#  define GLX_GLXEXT_PROTOTYPES
#  if !defined(__APPLE__)
#    include <GL/glew.h>
#    include <GL/glxew.h>
#  endif
#  include <GL/glut.h>
#elif defined(__APPLE__)
#  include <OpenGL/OpenGL.h>
#  include <GLUT/glut.h>
// GL_ARB_texture_float
#  define GL_RGBA32F GL_RGBA32F_ARB
#  define GL_RGB32F GL_RGB32F_ARB
#  define GL_ALPHA32F GL_ALPHA32F_ARB
#  define GL_INTENSITY32F GL_INTENSITY32F_ARB
#  define GL_LUMINANCE32F GL_LUMINANCE32F_ARB
#  define GL_LUMINANCE_ALPHA32F GL_LUMINANCE_ALPHA32F_ARB
#  define GL_RGBA16F GL_RGBA16F_ARB
#  define GL_RGB16F GL_RGB16F_ARB
#  define GL_ALPHA16F GL_ALPHA16F_ARB
#  define GL_INTENSITY16F GL_INTENSITY16F_ARB
#  define GL_LUMINANCE16F GL_LUMINANCE16F_ARB
#  define GL_LUMINANCE_ALPHA16F GL_LUMINANCE_ALPHA16F_ARB
// GL_EXT_transform_feedback
#  define glBindBufferRange glBindBufferRangeEXT
#  define glBindBufferOffset glBindBufferOffsetEXT
#  define glBindBufferBase glBindBufferBaseEXT
#  define glBeginTransformFeedback glBeginTransformFeedbackEXT
#  define glEndTransformFeedback glEndTransformFeedbackEXT
#  define glTransformFeedbackVaryings glTransformFeedbackVaryingsEXT
#  define glGetTransformFeedbackVarying glGetTransformFeedbackVaryingEXT
#  define glGetIntegerIndexedv glGetIntegerIndexedvEXT
#  define glGetBooleanIndexedv glGetBooleanIndexedvEXT
#  define GL_TRANSFORM_FEEDBACK_BUFFER GL_TRANSFORM_FEEDBACK_BUFFER_EXT
#  define GL_TRANSFORM_FEEDBACK_BUFFER_START GL_TRANSFORM_FEEDBACK_BUFFER_START_EXT
#  define GL_TRANSFORM_FEEDBACK_BUFFER_SIZE GL_TRANSFORM_FEEDBACK_BUFFER_SIZE_EXT
#  define GL_TRANSFORM_FEEDBACK_BUFFER_BINDING GL_TRANSFORM_FEEDBACK_BUFFER_BINDING_EXT
#  define GL_INTERLEAVED_ATTRIBS GL_INTERLEAVED_ATTRIBS_EXT
#  define GL_SEPARATE_ATTRIBS GL_SEPARATE_ATTRIBS_EXT
#  define GL_PRIMITIVES_GENERATED GL_PRIMITIVES_GENERATED_EXT
#  define GL_TRANSFORM_FEEDBACK_PRIMITIVES_WRITTEN GL_TRANSFORM_FEEDBACK_PRIMITIVES_WRITTEN_EXT
#  define GL_RASTERIZER_DISCARD GL_RASTERIZER_DISCARD_EXT
#  define GL_MAX_TRANSFORM_FEEDBACK_INTERLEAVED_COMPONENTS GL_MAX_TRANSFORM_FEEDBACK_INTERLEAVED_COMPONENTS_EXT
#  define GL_MAX_TRANSFORM_FEEDBACK_SEPARATE_ATTRIBS GL_MAX_TRANSFORM_FEEDBACK_SEPARATE_ATTRIBS_EXT
#  define GL_MAX_TRANSFORM_FEEDBACK_SEPARATE_COMPONENTS GL_MAX_TRANSFORM_FEEDBACK_SEPARATE_COMPONENTS_EXT
#  define GL_TRANSFORM_FEEDBACK_VARYINGS GL_TRANSFORM_FEEDBACK_VARYINGS_EXT
#  define GL_TRANSFORM_FEEDBACK_BUFFER_MODE GL_TRANSFORM_FEEDBACK_BUFFER_MODE_EXT
#  define GL_TRANSFORM_FEEDBACK_VARYING_MAX_LENGTH GL_TRANSFORM_FEEDBACK_VARYING_MAX_LENGTH_EXT
// GL_APPLE_vertex_array_object
#  define glGenVertexArrays glGenVertexArraysAPPLE
#  define glBindVertexArray glBindVertexArrayAPPLE
#  define glDeleteVertexArrays glDeleteVertexArraysAPPLE
#  define glIsVertexArray glIsVertexArrayAPPLE
#  define GL_VERTEX_ARRAY_BINDING GL_VERTEX_ARRAY_BINDING_APPLE
#else
#  error "This platform is not supported."
#endif

namespace gg
{
  /*
  ** ゲームグラフィックス特論の都合にもとづく初期化
  **
  **    OpenGL のレンダリングコンテキストを作成後に実行する
  */
  extern void ggInit(void);

  /*
  ** OpenGL のエラーチェック
  **
  **    OpenGL の API を呼び出し直後に実行すればエラーのあるときにメッセージを表示する
  **    msg はメッセージに乗じる文字列
  */
  extern void ggError(const char *msg = 0);

  /*
  ** FBO のエラーチェック
  **
  **    FBO の API を呼び出し直後に実行すればエラーのあるときにメッセージを表示する
  **    msg はメッセージに乗じる文字列
  */
  extern void ggFBOError(const char *msg = 0);

  /*
  ** 基底クラス
  */
  class Gg
  {
  public:
    virtual ~Gg(void) {}
  };
  
  /*
  ** 変換行列
  */
  class GgMatrix
    : public Gg
  {
    // 変換行列の要素
    GLfloat array[16];
    
    // 行列 a とベクトル b の積をベクトル c に代入する
    void projection(GLfloat *c, const GLfloat *a, const GLfloat *b) const;
    
    // 行列 a と行列 b の積を行列 c に代入する
    void multiply(GLfloat *c, const GLfloat *a, const GLfloat *b) const;
    
  public:
    
    // コンストラクタ
    GgMatrix(void) {}
    GgMatrix(const GLfloat *a)
    {
      load(a);
    }
    GgMatrix(const GgMatrix &m)
    {
      load(m);
    }
    
    // デストラクタ
    virtual ~GgMatrix(void) {}
    
    // 演算子
    GgMatrix &multiply(const GgMatrix &m, const GgMatrix &n)
    {
      multiply(array, m.array, n.array);
      return *this;
    }
    GgMatrix &multiply(const GgMatrix &m, const GLfloat *a)
    {
      multiply(array, m.array, a);
      return *this;
    }
    GgMatrix &multiply(const GLfloat *a)
    {
      GLfloat t[16]; multiply(t, array, a);
      memcpy(array, t, sizeof array); return *this;
    }
    GgMatrix &multiply(const GgMatrix &m)
    {
      return multiply(m.array);
    }
    GgMatrix &operator=(const GLfloat *a)
    {
      return load(a);
    }
    GgMatrix &operator=(const GgMatrix &m)
    {
      return load(m);
    }
    GgMatrix operator*(const GLfloat *a) const
    {
      GgMatrix t;
      t.multiply(t.array, this->array, a);
      return t;
    }
    GgMatrix operator*(const GgMatrix &m) const
    {
      GgMatrix t;
      t.multiply(t.array, this->array, m.array);
      return t;
    }
    GgMatrix &operator*=(const GLfloat *a)
    {
      return multiply(a);
    }
    GgMatrix &operator*=(const GgMatrix &m)
    {
      return multiply(m);
    }
    
    // 変換行列の読み込み
    GgMatrix &load(const GLfloat *a)
    {
      memcpy(array, a, sizeof array);
      return *this;
    }
    GgMatrix &load(const GgMatrix &m)
    {
      return load(m.array);
    }
    
    // 単位行列を設定する
    GgMatrix &loadIdentity(void);
    
    // 平行移動の変換行列を設定する
    GgMatrix &loadTranslate(GLfloat x, GLfloat y, GLfloat z, GLfloat w = 1.0f);
    GgMatrix &loadTranslate(const GLfloat *t)
    {
      return loadTranslate(t[0], t[1], t[2], t[3]);
    }
    
    // 拡大縮小の変換行列を設定する
    GgMatrix &loadScale(GLfloat x, GLfloat y, GLfloat z, GLfloat w = 1.0f);
    GgMatrix &loadScale(const GLfloat *s)
    {
      return loadScale(s[0], s[1], s[2], s[3]);
    }
    
    // 回転の変換行列を設定する
    GgMatrix &loadRotateX(GLfloat a);
    GgMatrix &loadRotateY(GLfloat a);
    GgMatrix &loadRotateZ(GLfloat a);
    GgMatrix &loadRotate(GLfloat x, GLfloat y, GLfloat z, GLfloat a);
    GgMatrix &loadRotate(const GLfloat *r)
    {
      return loadRotate(r[0], r[1], r[2], r[3]);
    }
    
    // 視野変換行列を設定する
    GgMatrix &loadLookat(GLfloat ex, GLfloat ey, GLfloat ez, GLfloat tx, GLfloat ty, GLfloat tz, GLfloat ux, GLfloat uy, GLfloat uz);
    GgMatrix &loadLookat(const GLfloat *e, const GLfloat *t, const GLfloat *u)
    {
      return loadLookat(e[0], e[1], e[2], t[0], t[1], t[2], u[0], u[1], u[2]);
    }
    
    // 直交投影変換行列を設定する
    GgMatrix &loadOrthogonal(GLfloat left, GLfloat right, GLfloat bottom, GLfloat top, GLfloat zNear, GLfloat zFar);
    
    // 透視透視投影変換行列を設定する
    GgMatrix &loadFrustum(GLfloat left, GLfloat right, GLfloat bottom, GLfloat top, GLfloat zNear, GLfloat zFar);
    
    // 画角を指定して透視投影変換行列を設定する
    GgMatrix &loadPerspective(GLfloat fovy, GLfloat aspect, GLfloat zNear, GLfloat zFar);
    
    // 転置行列を設定する
    GgMatrix &loadTranspose(const GgMatrix &m);
    
    // 逆行列を設定する
    GgMatrix &loadInvert(const GgMatrix &m);
    
    // 法線変換行列を設定する
    GgMatrix &loadNormal(const GgMatrix &m);
    
    // 平行移動変換を乗じる
    GgMatrix &translate(GLfloat x, GLfloat y, GLfloat z, GLfloat w = 1.0f)
    {
      GgMatrix m; m.loadTranslate(x, y, z, w); multiply(m);
      return *this;
    }
    GgMatrix &translate(const GLfloat *t)
    {
      return translate(t[0], t[1], t[2], t[3]);
    }
    
    // 拡大縮小変換を乗じる
    GgMatrix &scale(GLfloat x, GLfloat y, GLfloat z, GLfloat w = 1.0f)
    {
      GgMatrix m;
      m.loadScale(x, y, z, w);
      multiply(m);
      return *this;
    }
    GgMatrix &scale(const GLfloat *s)
    {
      return scale(s[0], s[1], s[2], s[3]);
    }
    
    // 回転変換を乗じる
    GgMatrix &rotateX(GLfloat a)
    {
      GgMatrix m;
      m.loadRotateX(a);
      multiply(m);
      return *this;
    }
    GgMatrix &rotateY(GLfloat a)
    {
      GgMatrix m;
      m.loadRotateY(a);
      multiply(m);
      return *this;
    }
    GgMatrix &rotateZ(GLfloat a)
    {
      GgMatrix m;
      m.loadRotateZ(a);
      multiply(m);
      return *this;
    }
    GgMatrix &rotate(GLfloat x, GLfloat y, GLfloat z, GLfloat a)
    {
      GgMatrix m;
      m.loadRotate(x, y, z, a);
      multiply(m);
      return *this;
    }
    GgMatrix &rotate(const GLfloat *r)
    {
      return rotate(r[0], r[1], r[2], r[3]);
    }
    
    // 視野変換を乗じる
    GgMatrix &lookat(GLfloat ex, GLfloat ey, GLfloat ez, GLfloat tx, GLfloat ty, GLfloat tz, GLfloat ux, GLfloat uy, GLfloat uz);
    GgMatrix &lookat(const GLfloat *e, const GLfloat *t, const GLfloat *u)
    {
      return lookat(e[0], e[1], e[2], t[0], t[1], t[2], u[0], u[1], u[2]);
    }
    
    // 直交投影変換を乗じる
    GgMatrix &orthogonal(GLfloat left, GLfloat right, GLfloat bottom, GLfloat top, GLfloat zNear, GLfloat zFar);
    
    // 透視投影変換を乗じる
    GgMatrix &frustum(GLfloat left, GLfloat right, GLfloat bottom, GLfloat top, GLfloat zNear, GLfloat zFar);
    
    // 画角を指定して透視投影変換を乗じる
    GgMatrix &perspective(GLfloat fovy, GLfloat aspect, GLfloat zNear, GLfloat zFar);
    
    // 転置行列を得る
    GgMatrix transpose(void) const
    {
      GgMatrix t;
      return t.loadTranspose(*this);
    }
    
    // 逆行列を得る
    GgMatrix invert(void) const
    {
      GgMatrix t;
      return t.loadInvert(*this);
    }
    
    // 法線変換行列を得る
    GgMatrix normal(void) const
    {
      GgMatrix t;
      return t.loadNormal(*this);
    }
    
    // ベクトルに対して投影変換を行う
    void projection(GLfloat *c, const GLfloat *v) const
    {
      projection(c, array, v);
    }
    
    // 変換行列を得る
    const GLfloat *get(void) const
    {
      return array;
    }
  };
  
  /*
  ** 四元数
  */
  class GgQuaternion
    : public Gg
  {
    // 四元数の要素
    GLfloat array[4];
    
    // 四元数 p と四元数 q の和を四元数 r に求める
    void add(GLfloat *r, const GLfloat *p, const GLfloat *q) const;
    
    // 四元数 p と四元数 q の差を四元数 r に求める
    void subtract(GLfloat *r, const GLfloat *p, const GLfloat *q) const;
    
    // 四元数 p と四元数 q の積を四元数 r に求める
    void multiply(GLfloat *r, const GLfloat *p, const GLfloat *q) const;
    
    // 四元数 q が表す回転の変換行列を m に求める
    void toMatrix(GLfloat *m, const GLfloat *q) const;
    
    // 回転の変換行列 m が表す四元数を q に求める
    void toQuaternion(GLfloat *q, const GLfloat *m) const;
    
  public:
    
    // コンストラクタ
    GgQuaternion(void) {}
    GgQuaternion(GLfloat x, GLfloat y, GLfloat z, GLfloat w)
    {
      load(x, y, z, w);
    }
    GgQuaternion(const GLfloat *a)
    {
      load(a);
    }
    GgQuaternion(const GgQuaternion &q)
    {
      load(q);
    }
    
    // デストラクタ
    virtual ~GgQuaternion(void) {}
    
    // 演算子
    GgQuaternion &operator=(const GLfloat *a)
    {
      return load(a);
    }
    GgQuaternion &operator=(const GgQuaternion &q)
    {
      return load(q);
    }
    GgQuaternion operator+(const GLfloat *a) const
    {
      GgQuaternion t;
      t.add(t.array, this->array, a);
      return t;
    }
    GgQuaternion operator+(const GgQuaternion &q) const
    {
      GgQuaternion t;
      t.add(t.array, this->array, q.array);
      return t;
    }
    GgQuaternion &operator+=(const GLfloat *a)
    {
      return add(a);
    }
    GgQuaternion &operator+=(const GgQuaternion &q)
    {
      return add(q);
    }
    GgQuaternion operator-(const GLfloat *a) const
    {
      GgQuaternion t;
      t.subtract(t.array, this->array, a);
      return t;
    }
    GgQuaternion operator-(const GgQuaternion &q) const
    {
      GgQuaternion t;
      t.subtract(t.array, this->array, q.array);
      return t;
    }
    GgQuaternion &operator-=(const GLfloat *a)
    {
      return subtract(a);
    }
    GgQuaternion &operator-=(const GgQuaternion &q)
    {
      return subtract(q);
    }
    GgQuaternion operator*(const GLfloat *a) const
    {
      GgQuaternion t;
      t.multiply(t.array, this->array, a);
      return t;
    }
    GgQuaternion operator*(const GgQuaternion &q) const
    {
      GgQuaternion t;
      t.multiply(t.array, this->array, q.array);
      return t;
    }
    GgQuaternion &operator*=(const GLfloat *a)
    {
      return multiply(a);
    }
    GgQuaternion &operator*=(const GgQuaternion &q)
    {
      return multiply(q);
    }
    
    // 四元数を設定する
    GgQuaternion &load(GLfloat x, GLfloat y, GLfloat z, GLfloat w)
    {
      array[0] = x;
      array[1] = y;
      array[2] = z;
      array[3] = w;
      return *this;
    }
    GgQuaternion &load(const GLfloat *a)
    {
      return load(a[0], a[1], a[2], a[3]);
    }
    GgQuaternion &load(const GgQuaternion &q)
    {
      return load(q.array);
    }
    
    // 回転の変換行列 m を表す四元数を設定する
    GgQuaternion &loadMatrix(const GLfloat *m)
    {
      toQuaternion(array, m); return *this;
    }
    
    // 単位元を設定する
    GgQuaternion &loadIdentity(void)
    {
      return load(0.0f, 0.0f, 0.0f, 1.0f);
    }
    
    // (x, y, z) を軸として角度 a 回転する資源数を設定する
    GgQuaternion &loadRotate(GLfloat x, GLfloat y, GLfloat z, GLfloat a);
    GgQuaternion &loadRotate(const GLfloat *v, GLfloat a)
    {
      return loadRotate(v[0], v[1], v[2], a);
    }
    
    // オイラー角 (h, p, r) で与えられた回転を表す四元数を設定する
    GgQuaternion &loadEuler(GLfloat h, GLfloat p, GLfloat r);
    GgQuaternion &loadEuler(const GLfloat *e)
    {
      return loadEuler(e[0], e[1], e[2]);
    }
    
    // 四元数の和を求める
    GgQuaternion &add(const GgQuaternion &p, const GgQuaternion &q)
    {
      add(array, p.array, q.array);
      return *this;
    }
    GgQuaternion &add(const GgQuaternion &q, const GLfloat *a)
    {
      add(array, q.array, a);
      return *this;
    }
    GgQuaternion &add(const GLfloat *a)
    {
      GLfloat t[4];
      add(t, array, a);
      return load(t);
    }
    GgQuaternion &add(const GgQuaternion &q)
    {
      return add(q.array);
    }
    
    // 四元数の差を求める
    GgQuaternion &subtract(const GgQuaternion &p, const GgQuaternion &q)
    {
      subtract(array, p.array, q.array);
      return *this;
    }
    GgQuaternion &subtract(const GgQuaternion &q, const GLfloat *a)
    {
      subtract(array, q.array, a);
      return *this;
    }
    GgQuaternion &subtract(const GLfloat *a)
    {
      GLfloat t[4];
      subtract(t, array, a);
      return load(t);
    }
    GgQuaternion &subtract(const GgQuaternion &q)
    {
      return subtract(q.array);
    }
    
    // 四元数の積を求める
    GgQuaternion &multiply(const GgQuaternion &p, const GgQuaternion &q)
    {
      multiply(array, p.array, q.array);
      return *this;
    }
    GgQuaternion &multiply(const GgQuaternion &q, const GLfloat *a)
    {
      multiply(array, q.array, a);
      return *this;
    }
    GgQuaternion &multiply(const GLfloat *a)
    {
      GLfloat t[4]; multiply(t, array, a);
      return load(t);
    }
    GgQuaternion &multiply(const GgQuaternion &q)
    {
      return multiply(q.array);
    }
    
    // 四元数のノルムを求める
    GLfloat norm(void) const;
    
    // 共役四元数を求める
    GgQuaternion conjugate(void) const;
    
    // 四元数の逆を求める
    GgQuaternion invert(void) const;
    
    // 四元数を正規化する
    GgQuaternion normalize(void) const;
    
    // 四元数を求める
    const GLfloat *get(void) const
    {
      return array;
    }
    void get(GLfloat *a) const
    {
      a[0] = array[0];
      a[1] = array[1];
      a[2] = array[2];
      a[3] = array[3];
    }
    
    // 四元数が表す回転の行列を m に求める
    void getMatrix(GLfloat *m) const
    {
      toMatrix(m, array);
    }
  };

  /*
  ** 属性データ
  **
  **    材質・テクスチャ・シェーダの基底クラス
  **    インスタンスは複数のオブジェクトから参照されることを想定する
  **    そのためこのクラスでは参照カウントを管理する
  */
  class GgAttribute
    : public Gg
  {
    // 参照カウント
    int count;
    
  protected:
    
    // 属性の結合
    template<class T> void bindAttribute(T *&target, T *instance)
    {
      target = instance;
      if (target) target->inc();
    }
    
    // 属性の解放
    template<class T> void unbindAttribute(T *&target)
    {
      if (target && target->dec() <= 0) delete target;
    }

  public:

    // コンストラクタ
    //    参照カウントを初期化する
    GgAttribute(void)
    {
      count = 0;
    }

    // デストラクタ
    virtual ~GgAttribute(void) {}

    // 参照カウンタの増減
    int inc(void)
    {
      return ++count;
    }
    int dec(void)
    {
      return --count;
    }
  };
  
  /*
  ** 変換
  **
  **    シェーダで参照する変換を定義するための基底クラス
  */
  class GgTransform
    : public GgAttribute
  {
  public:

    // デストラクタ
    virtual ~GgTransform(void) {}

    // 変換行列の適用
    virtual unsigned int use(const GLint *loc, unsigned int n) const
    {
      return 0;
    }
  };

  /*
  ** 光源
  **
  **    シェーダで参照する光源を定義するための基底クラス
  */
  class GgLight
    : public GgAttribute
  {
  public:

    // デストラクタ
    virtual ~GgLight(void) {}

    // 光源の適用
    virtual unsigned int use(const GLint *loc, unsigned int n) const
    {
      return 0;
    }
  };

  /*
  ** 材質
  **
  **    シェーダで参照する材質を定義するための基底クラス
  */
  class GgMaterial
    : public GgAttribute
  {
  public:

    // デストラクタ
    virtual ~GgMaterial(void) {}

    // 材質の使用
    virtual unsigned int use(const GLint *loc, unsigned int n) const
    {
      return 0;
    }
  };

  /*
  ** テクスチャ
  **
  **    拡散反射色テクスチャを読み込んでテクスチャオブジェクトを作成する
  */
  class GgTexture
    : public GgAttribute
  {
    // テクスチャ名
    GLuint texture;
    
    // テクスチャオブジェクトを作成する
    void init(void) { glGenTextures(1, &texture); }

    // テクスチャオブジェクトを破棄する
    void cleanup(void) { glDeleteTextures(1, &texture); }

    // 代入演算子
    //    代入すると代入先から参照していたテクスチャオブジェクトが参照できなくなるので禁止
    GgTexture &operator=(const GgTexture &o);

  protected:

    // テクスチャオブジェクトを参照する
    GLuint getTexture(void) const
    {
      return texture;
    }

  public:

    // コンストラクタ
    //    テクスチャオブジェクトを生成する
    GgTexture(void)
    {
      init();
    }

    // コンストラクタ
    //    テクスチャオブジェクトを作成して画像を読み込む
    GgTexture(
      const char *name,                   // 画像ファイル名（3/4 チャネルの RAW 画像）
      int width, int height,              // 画像の幅と高さ（2^n 画素）
      GLenum format = GL_RGB              // 読み込む画像の書式 (GL_RGB/GL_RGBA)
      )
    {
      init();
      load(name, width, height, format);
    }

    // デストラクタ
    //    テクスチャオブジェクトを破棄する
    virtual ~GgTexture(void)
    {
      cleanup();
    }
    
    // 拡散反射色テクスチャを読み込む
    //    name: ファイル名, width, height: 幅と高さ (2^n), format: GL_RGB か GL_RGBA
    void load(const char *name, int width, int height, GLenum format = GL_RGB) const;
    
    // テクスチャオブジェクトを結合する
    //    このテクスチャを使用する際に呼び出す
    //    unit: 使用するテクスチャユニット番号（0～）
    void use(unsigned int unit) const
    {
      glActiveTexture(GL_TEXTURE0 + unit);
      glBindTexture(GL_TEXTURE_2D, texture);
    }
    
    // テクスチャオブジェクトを解放する
    //    このテクスチャを使用しなくなったら呼び出す
    void unuse(void) const
    {
      glBindTexture(GL_TEXTURE_2D, 0);
      glActiveTexture(GL_TEXTURE0);
    }
  };

  /*
  ** 法線マップ
  **
  **    高さマップ（グレイスケール画像）を読み込んで法線マップを作成する
  */
  class GgNormalTexture
    : public GgTexture
  {
    // 代入演算子
    //    代入すると代入先から参照していたテクスチャオブジェクトが参照できなくなるので禁止
    GgNormalTexture &operator=(const GgNormalTexture &o);

  public:

    // コンストラクタ
    GgNormalTexture(void) {}

    // コンストラクタ
    //    テクスチャオブジェクトを作成して画像を読み込む
    GgNormalTexture(
      const char *name,                   // 画像ファイル名（1 チャネルの RAW 画像）
      int width, int height,              // 画像の幅と高さ（2^n 画素）
      float nz = 1.0f                     // 法線マップの z 成分の値
      ) : GgTexture()                     // テクスチャオブジェクトを作成する
    { load(name, width, height, nz); }

    // デストラクタ
    virtual ~GgNormalTexture(void) {}

    // 高さマップを読み込んで法線マップを作成する
    //    name: ファイル名, width, height: 幅と高さ (2^n), nz: 法線マップの z 成分の値
    void load(const char *name, int width, int height, float nz = 1.0f) const;
  };

  /*
  ** シェーダ
  **
  **    シェーダの基底クラス
  */
  class GgShader
    : public GgAttribute
  {
    // プログラム名
    GLuint program;
    
    // シェーダオブジェクトを作成する
    void init(void)
    {
      program = glCreateProgram();
    }

    // 代入演算子
    //    代入すると代入先から参照していたプログラムオブジェクトが参照できなくなるので禁止
    GgShader &operator=(const GgShader &o);
    
    // シェーダのソースプログラムを読み込む
    bool readShaderSource(GLuint shader, const char *name);
    
    // シェーダのソースプログラムのコンパイル情報を表示する
    void printShaderInfoLog(GLuint shader);

    // シェーダのオブジェクトプログラムのリンク情報を表示する
    void printProgramInfoLog(GLuint program);
    
  protected:
    
    // プログラム名を取得する
    GLuint getProgram(void)
    {
      return program;
    }
    
  public:
    
    // コンストラクタ
    GgShader(void)
    {
      init();
    }

    // コンストラクタ
    //    シェーダのソースプログラムを読み込んでコンパイル・リンクしてプログラムオブジェクトを作成する
    GgShader(
      const char *vert,                   // バーテックスシェーダのソースファイル名
      const char *frag,                   // フラグメントシェーダのソースファイル名
      const char *geom = 0,               // ジオメトリシェーダのソースファイル名（0 なら不使用）
      GLenum input = GL_TRIANGLES,        // ジオメトリシェーダの入力プリミティブ
      GLenum output = GL_TRIANGLE_STRIP,  // ジオメトリシェーダの出力プリミティブ
      int nvarying = 0,                   // フィードバック用 varying 変数の数（0 なら不使用）
      const char **varyings = 0           // フィードバック用 varying 変数のリスト
      )
    {
      init();
      load(vert, frag, geom, input, output, nvarying, varyings);
    }
    
    // コピーコンストラクタ
    GgShader(const GgShader &o)
      : GgAttribute(o)
    {
      program = o.program;
    }

    // デストラクタ
    //    プログラムオブジェクトを破棄する
    virtual ~GgShader(void)
    {
      glDeleteProgram(program);
    }

    // シェーダのソースプログラムを読み込んでコンパイル・リンクしてプログラムオブジェクトを作成する
    bool load(const char *vert, const char *frag,
      const char *geom = 0, GLenum input = GL_TRIANGLES, GLenum output = GL_TRIANGLE_STRIP,
      int nvarying = 0, const char **varyings = 0);
    
    // シェーダを初期設定して attribute 変数の場所を取得する
    virtual unsigned int use(GLint *loc, unsigned int n) const
    {
      glUseProgram(program);
      return 0;
    }
    
    // シェーダプログラムの使用を終了する（固定機能シェーダに戻す）時に呼び出す
    void unuse(void) const
    {
      glUseProgram(0);
    }
  };
  
  /*
  ** 形状データ
  **
  **    形状データの基底クラス
  **    このクラスから使用するシェーダを参照する
  **    シェーダのインスタンスを結合したら参照カウントをインクリメントする
  **    シェーダのインスタンスの結合を解除したら参照カウントをデクリメントし，0 になったらシェーダを削除する
  */
  class GgShape
    : public Gg
  {
    // シェーダー
    GgShader *shader;
    
    // シェーダを結合する
    //    インスタンスにシェーダ s を設定して s の参照カウントをインクリメントする
    void bind(GgShader *s)
    {
      shader = s;
      if (shader) shader->inc();
    }
    
    // シェーダを解放する
    //    結合しているシェーダの参照カウンタをデクリメントして 0 になったらシェーダを破棄する
    void unbind(void)
    {
      if (shader && shader->dec() <= 0) delete shader;
    }
    
  public:
    
    // コンストラクタ
    GgShape(void)
    {
      shader = 0;
    }
    
    // コピーコンストラクタ
    GgShape(const GgShape &o)
    {
      bind(o.shader);
    }
    
    // デストラクタ
    virtual ~GgShape(void)
    {
      unbind();
    }
    
    // 代入演算子
    GgShape &operator=(const GgShape &o)
    {
      if (this != &o) setShader(o.shader);
      return *this;
    }
    
    // 形状データにシェーダのインスタンス s を結合する
    //    それまで結合されていたシェーダの参照カウントをデクリメントして 0 になったらそのシェーダを破棄する
    //    新しいシェーダ s を結合して s の参照カウントをインクリメントする
    void setShader(GgShader *s)
    {
      unbind();
      bind(s);
    }
    
    // この形状データで使用しているシェーダを得る
    GgShader *getShader(void) const
    {
      return shader;
    }
    
    // この形状を描画する手続きをオーバーライドする
    virtual void (draw(void) const) = 0;
  };
  
  /*
  ** 矩形
  **
  **    xy 平面上の矩形の形状データ
  */
  class GgRectangle
    : public GgShape
  {
    // 頂点の位置と法線ベクトル
    GLfloat vert[4][3], norm[4][3];
    
    // インスタンスのコピー
    void copy(const GgRectangle &o)
    {
      memcpy(vert, o.vert, sizeof vert);
      memcpy(norm, o.norm, sizeof norm);
    }
    
  public:
    
    // コンストラクタ
    GgRectangle(void) {}
    
    // コンストラクタ
    //    幅 w と高さ h を指定して矩形を作成する
    GgRectangle(GLfloat w, GLfloat h)
    {
      resize(w, h);
    }
    
    // コピーコンストラクタ
    GgRectangle(const GgRectangle &o)
      : GgShape(o)
    {
      copy(o);
    }
    
    // デストラクタ
    virtual ~GgRectangle(void) {}
    
    // 代入演算子
    GgRectangle &operator=(const GgRectangle &o)
    {
      if (this != &o)
      {
        GgShape::operator=(o);
        copy(o);
      }
      return *this;
    }
    
    // 矩形のサイズを変更する
    //    w, h: 矩形の幅と高さ
    void resize(GLfloat w, GLfloat h);
    
    // 矩形を描画する手続き
    virtual void draw(void) const;
  };

  /*
  ** 点群
  **
  **    頂点配列を使用する形状データのための基底クラス
  */
  class GgPoints
    : public GgShape
  {
    // 頂点データ数
    unsigned int n;

    // 頂点バッファオブジェクト
    GLuint pvbuf;
    
    // インスタンスの初期化
    void init(void)
    {
      n = 0;
      glGenBuffers(1, &pvbuf);
    }
    
    // インスタンスの破棄
    void cleanup(void)
    {
      glDeleteBuffers(1, &pvbuf);
    }

    // 代入演算子
    //    代入により代入先から参照していた頂点バッファオブジェクトが参照できなくなるので禁止
    GgPoints &operator=(const GgPoints &o);
    
  protected:

    // 保持している頂点データ数を調べる
    unsigned int getN(void) const
    {
      return n;
    }
    
    // 保持している頂点バッファオブジェクトを調べる
    GLuint getPVbuf(void) const
    {
      return pvbuf;
    }
    
  public:
    
    // コンストラクタ
    GgPoints(void)
    {
      init();
    }
    
    // コンストラクタ
    //    n: 頂点データ数, vert: 格納する頂点データ
    GgPoints(int n, const GLfloat (*vert)[3])
    {
      init();
      load(n, vert);
    }

    // コピーコンストラクタ
    GgPoints(const GgPoints &o)
      : GgShape(o)
    {
      n = o.n;
      pvbuf = o.pvbuf;
    }
    
    // デストラクタ
    virtual ~GgPoints(void)
    {
      cleanup();
    }
    
    // メモリを確保して点データを格納する
    //    n: 頂点データ数, vert: 格納する頂点データ
    void load(int n, const GLfloat (*vert)[3]);

    // 点群を描画する手続き
    virtual void draw(void) const;
  };
  
  /*
  ** 三角形群
  **
  **    頂点属性のみで表された図形のための基底クラス
  */
  class GgTriangles
    : public GgPoints
  {
    // 代入演算子
    //    代入により代入先から参照していた頂点バッファオブジェクトが参照できなくなるので禁止
    GgTriangles &operator=(const GgTriangles &o);
    
  public:

    // コンストラクタ
    GgTriangles(void) {}

    // コンストラクタ
    //    n: 頂点データ数, vert: 格納する頂点データ
    GgTriangles(int n, const GLfloat (*vert)[3])
      : GgPoints(n, vert) {}

    // コピーコンストラクタ
    GgTriangles(const GgTriangles &o)
      : GgPoints(o) {}

    // デストラクタ
    virtual ~GgTriangles(void) {}

    // 三角形群を描画する手続き
    virtual void draw(void) const;
  };

  /*
  ** 三角形メッシュ
  **
  **    頂点インデックスを使用する図形のための基底クラス
  */
  class GgMesh
    : public GgTriangles
  {
    // 面データ数
    unsigned int f;

    // インデックスバッファオブジェクト
    GLuint fbuf;

    // インスタンスの初期化
    void init(void)
    {
      f = 0;
      glGenBuffers(1, &fbuf);
    }
    
    // インスタンスの破棄
    void cleanup(void)
    {
      glDeleteBuffers(1, &fbuf);
    }

    // 代入演算子
    //    代入すると代入先から参照していたインデックスバッファオブジェクトが参照できなくなるので禁止
    GgMesh &operator=(const GgMesh &o);

  protected:

    // 保持している面データ数を取得する
    unsigned int getF(void) const
    {
      return f;
    }

    // 保持しているインデックスバッファオブジェクトを調べる
    GLuint getFbuf(void) const
    {
      return fbuf;
    }
    
  public:

    // コンストラクタ
    GgMesh(void)
    {
      init();
    }

    // コンストラクタ
    //    n: 頂点数, vert: 格納する頂点データ
    //    f: 面データ数, face: 格納する頂点インデックスデータ
    GgMesh(int n, int f, const GLfloat (*vert)[3], const GLuint (*face)[3])
    {
      init();
      load(n, f, vert, face);
    }

    // コピーコンストラクタ
    GgMesh(const GgMesh &o)
      : GgTriangles(o)
    {
      f = o.f;
      fbuf = o.fbuf;
    }

    // デストラクタ
    virtual ~GgMesh(void) { cleanup(); }

    // メモリを確保してインデックスデータを格納する
    //    n: 頂点数, vert: 格納する頂点データ
    //    f: 面データ数, face: 格納する頂点インデックスデータ
    void load(int n, int f, const GLfloat (*vert)[3], const GLuint (*face)[3]);

    // 三角形メッシュを描画する手続き
    virtual void draw(void) const;
  };

  /*
  ** 三角形の形状データ
  **
  **    頂点インデックスを用いた形状データに法線の頂点属性を追加したもの
  */
  class GgObject
    : public GgMesh
  {
    // 法線の頂点バッファオブジェクト
    GLuint nvbuf;

    // インスタンスの初期化
    void init(void)
    {
      glGenBuffers(1, &nvbuf);
    }
    
    // インスタンスの破棄
    void cleanup(void)
    {
      glDeleteBuffers(1, &nvbuf);
    }

    // 代入演算子
    //    代入すると代入先から参照していた頂点バッファオブジェクトが参照できなくなるので禁止
    GgObject &operator=(const GgObject &o);

  protected:

    // 保持している法線の頂点バッファオブジェクトを調べる
    GLuint getNVbuf(void) const
    {
      return nvbuf;
    }
    
  public:

    // コンストラクタ
    GgObject(void)
    {
      init();
    }

    // コンストラクタ
    //    n: 頂点数, vert: 格納する頂点データ, norm: 格納する法線データ
    //    f: 面データ数, face: 格納する頂点インデックスデータ
    GgObject(int n, int f, const GLfloat (*vert)[3], const GLfloat (*norm)[3], const GLuint (*face)[3])
    {
      init();
      load(n, f, vert, norm, face);
    }

    // コピーコンストラクタ
    GgObject(const GgObject &o)
      : GgMesh(o)
    {
      nvbuf = o.nvbuf;
    }

    // デストラクタ
    virtual ~GgObject(void)
    {
      cleanup();
    }

    // メモリを確保してデータを格納する
    //    n: 頂点数, vert: 格納する頂点データ, norm: 格納する法線データ
    //    f: 面データ数, face: 格納する頂点インデックスデータ
    void load(int n, int f, const GLfloat (*vert)[3], const GLfloat (*norm)[3], const GLuint (*face)[3]);

    // 三角形の形状データを描画する手続き
    virtual void draw(void) const;
  };

  /*
  ** 楕円形
  **
  **    三角形の形状データで表した xy 平面上の楕円形
  */
  class GgEllipse
    : public GgObject
  {
    // 代入演算子
    //    代入すると代入先から参照していた頂点バッファオブジェクトが参照できなくなるので禁止
    GgEllipse &operator=(const GgEllipse &o);

  public:

    // コンストラクタ
    GgEllipse(void) {}

    // コンストラクタ
    //    サイズを指定して楕円形のインスタンスを作成する
    //    w: 楕円形の幅, h: 楕円形の高さ, slices: 辺の数（分割数）
    GgEllipse(GLfloat w, GLfloat h, int slices = 16)
    {
      resize(w, h, slices);
    }

    // コピーコンストラクタ
    GgEllipse(const GgEllipse &o)
      : GgObject(o) {}

    // デストラクタ
    virtual ~GgEllipse(void) {}

    // 楕円形のサイズと分割数を変更する
    //    w: 楕円形の幅, h: 楕円形の高さ, slices: 辺の数（分割数）
    void resize(GLfloat w, GLfloat h, int slices = 16);
  };

  /*
  ** 球
  **
  **    三角形の形状データで表した原点にある球
  */
  class GgSphere
    : public GgObject
  {
    // 代入演算子
    //    代入すると代入先から参照していた頂点バッファオブジェクトが参照できなくなるので禁止
    GgSphere &operator=(const GgSphere &o);

  public:

    // コンストラクタ
    GgSphere(void) {}

    // コンストラクタ
    //    サイズを指定して球のインスタンスを作成する
    //    diameter: 直径, slices: 経度方向の分割数, stacks: 緯度方向の分割数
    GgSphere(GLfloat diameter, int slices = 16, int stacks = 8)
    {
      resize(diameter, slices, stacks);
    }

    // コピーコンストラクタ
    GgSphere(const GgEllipse &o)
      : GgObject(o) {}

    // デストラクタ
    virtual ~GgSphere(void) {}

    // 球のサイズと分割数を変更する
    //    diameter: 直径, slices: 経度方向の分割数, stacks: 緯度方向の分割数
    void resize(GLfloat diameter, int slices = 16, int stacks = 8);
  };
  
  /*
  ** 三角形分割された Alias OBJ 形式のデータ
  **
  **    三角形分割された Alias OBJ 形式のデータによる三角形の形状データ
  */
  class GgObj
    : public GgObject
  {
    // 代入演算子
    //    代入すると代入先から参照していた頂点バッファオブジェクトが参照できなくなるので禁止
    GgObj &operator=(const GgObj &o);

  public:

    // コンストラクタ
    GgObj(void) {}

    // コンストラクタ
    //    Alias OBJ 形式のファイルを読み込んでインスタンスを作成する
    //    name: ファイル名, scale: 0 でなければ中心を原点にして各軸方向の大きさの最大値を scale にする
    GgObj(const char *name, GLfloat scale = 0.0f)
    {
      load(name, scale);
    }

     // コピーコンストラクタ
    GgObj(const GgObj &o)
      : GgObject(o) {}

   // デストラクタ
    virtual ~GgObj(void) {}

    // Alias OBJ 形式のファイルを読み込む
    //    name: ファイル名, scale: 0 でなければ中心を原点にして各軸方向の大きさの最大値を scale にする
    bool load(const char *name, GLfloat scale = 0.0f);
  };

  /*
  ** 簡易トラックボール処理
  */
  class GgTrackball
    : public Gg
  {
    int cx, cy;       // ドラッグ開始位置
    bool drag;        // ドラッグ中か否か
    float sx, sy;     // マウスの絶対位置→ウィンドウ内での相対位置の換算係数
    GgQuaternion cq;  // 回転の初期値 (四元数)
    GgQuaternion tq;  // ドラッグ中の回転 (四元数)
    GLfloat rt[16];   // 回転の変換行列
    
  public:

    // コンストラクタ
    GgTrackball(void);

    // デストラクタ
    virtual ~GgTrackball(void) {}

    // トラックボール処理の範囲指定
    //    ウィンドウのリサイズ時に呼び出す
    void region(int w, int h);

    // トラックボール処理の開始
    //    マウスのドラッグ開始時（マウスボタンを押したとき）に呼び出す
    void start(int x, int y);

    // 回転の変換行列の計算
    //    マウスのドラッグ中に呼び出す
    void motion(int x, int y);

    // トラックボール処理の停止
    //    マウスのドラッグ終了時（マウスボタンを離したとき）に呼び出す
    void stop(int x, int y);

    // 現在の回転の変換行列を得る
    const GLfloat *get(void) const
    {
      return rt;
    }
  };
}

#endif
