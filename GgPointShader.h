#ifndef __GG_POINTSHADER_H__
#define __GG_POINTSHADER_H__

/*
** 点群の描画
*/
#include "Gg.h"

namespace gg
{
  /*
  ** 変換
  **
  **    視野変換と投影変換を設定する
  */
  class GgPointTransform
    : public GgTransform
  {
    // 変換行列
    GgMatrix mp;      // 投影変換行列
    GgMatrix mw;      // モデルビュー変換行列
    
  protected:
    
    // 変換行列を取り出す
    const GgMatrix &getMp(void) const
    {
      return mp;
    }
    const GgMatrix &getMw(void) const
    {
      return mw;
    }
    
  public:

    // デストラクタ
    virtual ~GgPointTransform(void) {}
    
    // 変換行列の設定
    void loadProjectionMatrix(const GLfloat *m)
    {
      mp.load(m);
    }
    void loadProjectionMatrix(const GgMatrix &m)
    {
      mp.load(m);
    }
    void loadModelViewMatrix(const GLfloat *m)
    {
      mw.load(m);
    }
    void loadModelViewMatrix(const GgMatrix &m)
    {
      mw.load(m);
    }
    
    // 変換行列の適用
    virtual unsigned int use(const GLint *loc, unsigned int n) const
    {
      // 基底クラスの use() を呼び出して既に設定されている uniform 変数の数を得る
      //    loc: 変換行列の uniform 変数キュー
      //    n: 変換行列の uniform 変数キューに詰め込まれているデータ数
      //    i: 基底クラスでキューからデータを取り出したあとのキューの位置
      unsigned int i = GgTransform::use(loc, n);

      // uniform 変数に値を設定する
      //    キューにまだ取り出していないデータが残っていれば，その uniform 変数に値を設定する
      if (i + 1 <= n) glUniformMatrix4fv(loc[i], 1, GL_FALSE, (mp * mw).get());

      // i にはこのクラスで設定した uniform 変数の場所の数を加算する
      return i + 1;
    }
  };
  
  /*
  ** 材質
  **
  **    点の色
  */
  class GgPointMaterial
    : public GgMaterial
  {
    // 色
    GLfloat kdiff[4]; // 点の色

  public:

    // コンストラクタ
    GgPointMaterial(void) {};
    GgPointMaterial(GLfloat r, GLfloat g, GLfloat b, GLfloat a = 1.0f)
    {
      setColor(r, g, b, a);
    }
    GgPointMaterial(const GLfloat *c)
    {
      setColor(c);
    }

    // コピーコンストラクタ
    GgPointMaterial(const GgPointMaterial &m)
      : GgMaterial(m)
    {
      setColor(m.kdiff);
    }

    // デストラクタ
    virtual ~GgPointMaterial(void) {}

    // 代入演算子
    GgPointMaterial &operator=(const GgPointMaterial &m)
    {
      GgMaterial::operator=(m);
      setColor(m.kdiff);
      return *this;
    }

    // 点の色の設定
    void setColor(GLfloat r, GLfloat g, GLfloat b, GLfloat a = 1.0f)
    {
      kdiff[0] = r;
      kdiff[1] = g;
      kdiff[2] = b;
      kdiff[3] = a;
    }
    void setColor(const GLfloat *c)
    {
      setColor(c[0], c[1], c[2], c[3]);
    }

    // 点の色の使用
    virtual unsigned int use(const GLint *loc, unsigned int n) const
    {
      // 基底クラスの use() を呼び出して既に設定されている uniform 変数の数を得る
      //    loc: 変換行列の uniform 変数キュー
      //    n: 変換行列の uniform 変数キューに詰め込まれているデータ数
      //    i: 基底クラスでキューからデータを取り出したあとのキューの位置
      unsigned int i = GgMaterial::use(loc, n);

      // キューにまだ取り出していないデータが残っていれば，その uniform 変数に値を設定する
      if (i + 1 <= n) glUniform4fv(loc[i], 1, kdiff);
      
      // i にはこのクラスで設定した uniform 変数の場所の数を加算する
      return i + 1;
    }
  };

  /*
  ** シェーダー
  **
  **    点をソリッドカラーで描く
  */
  class GgPointShader
    : public GgShader
  {
    // 頂点の位置の attribute 変数の場所
    GLint pvLoc;

    // 変換
    GgTransform *transform;
    
    // シェーダに変換を結合する
    //    インスタンスに変換 m を設定して m の参照カウントをインクリメントする
    void bindTransform(GgTransform *m)
    {
      bindAttribute(transform, m);
    }
    
    // シェーダに結合した変換を解放する
    //    結合している変換の参照カウンタをデクリメントして 0 になったら変換を破棄する
    void unbindTransform(void)
    {
      unbindAttribute(transform);
    }
    
    // 材質
    GgMaterial *material;
    
    // シェーダに材質を結合する
    //    インスタンスに材質 k を設定して k の参照カウントをインクリメントする
    void bindMaterial(GgMaterial *k)
    {
      bindAttribute(material, k);
    }
    
    // シェーダに結合した材質を解放する
    //    結合している材質の参照カウンタをデクリメントして 0 になったら材質を破棄する
    void unbindMaterial(void)
    {
      unbindAttribute(material);
    }

  protected:
    
    // 変換行列の uniform 変数の場所
    GLint mLoc[32];   // キュー
    unsigned int nm;  // キューの長さ
    
    // 材質パラメータの uniform 変数の場所
    GLint kLoc[64];   // キュー
    unsigned int nk;  // キューの長さ
    
  public:
    
    // コンストラクタ
    GgPointShader(const char *vert = "GgPointShader.vert", const char *frag = "GgPointShader.frag",
      const char *geom = 0, GLenum input = GL_POINTS, GLenum output = GL_TRIANGLE_STRIP,
      int nvarying = 0, const char **varyings = 0);
    
    // コピーコンストラクタ
    GgPointShader(const GgPointShader &o)
      : GgShader(o)
    {
      pvLoc = o.pvLoc;
      bindTransform(o.transform);
      bindMaterial(o.material);
      memcpy(mLoc, o.mLoc, sizeof mLoc);
      memcpy(kLoc, o.kLoc, sizeof kLoc);
      nm = o.nm;
      nk = o.nk;
    }
    
    // デストラクタ
    virtual ~GgPointShader(void)
    {
      unbindTransform();
      unbindMaterial();
    }
    
    // シェーダに変換のインスタンス t を結合する
    void setTransform(GgTransform *t)
    {
      unbindTransform();
      bindTransform(t);
    }
    
    // 現在の変換を取得する
    GgTransform *getTransform(void) const
    {
      return transform;
    }
    
    // シェーダに材質のインスタンス m を結合する
    void setMaterial(GgMaterial *m)
    {
      unbindMaterial();
      bindMaterial(m);
    }
    
    // 現在の材質を取得する
    GgMaterial *getMaterial(void) const
    {
      return material;
    }
    
    // シェーダを初期設定して attribute 変数の場所を取得する
    virtual unsigned int use(GLint *loc, unsigned int n) const;
  };
}

#endif
