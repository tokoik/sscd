#ifndef __GG_SIMPLESHADER_H__
#define __GG_SIMPLESHADER_H__

/*
** 単純な陰影付け
*/
#include "GgPointShader.h"

namespace gg
{
  /*
  ** 変換
  **
  **    陰影付けを考慮した座標変換
  */
  class GgSimpleTransform
    : public GgPointTransform
  {
  public:
    
    // デストラクタ
    virtual ~GgSimpleTransform(void) {}
    
    // 変換行列の適用
    virtual unsigned int use(const GLint *loc, unsigned int n) const
    {
      // 基底クラスの use() を呼び出して既に設定されている uniform 変数の数を得る
      //    loc: 変換行列の uniform 変数キュー
      //    n: 変換行列の uniform 変数キューに詰め込まれているデータ数
      //    i: 基底クラスでキューからデータを取り出したあとのキューの位置
      unsigned int i = GgPointTransform::use(loc, n);

      // uniform 変数に値を設定する
      //    キューにまだ取り出していないデータが残っていれば，その uniform 変数に値を設定する
      if (i + 2 <= n) {
        glUniformMatrix4fv(loc[i + 0], 1, GL_FALSE, getMw().get());
        glUniformMatrix4fv(loc[i + 1], 1, GL_FALSE, getMw().normal().get());
      }
      
      // n にはこのクラスで設定した uniform 変数の場所の数を加算する
      return i + 2;
    }
  };
  
  /*
  ** 光源
  **
  **    Phong の陰影付けに対応した光源
  **    GgPointShader には光源が無いので GgLight を継承する
  */
  class GgSimpleLight
    : public GgLight
  {
    GLfloat ldiff[4]; // 光源強度の拡散反射光成分
    GLfloat lspec[4]; // 光源強度の鏡面反射光成分
    GLfloat lamb[4];  // 光源強度の環境光成分
    GLfloat lpos[4];  // 光源位置
    GgMatrix lm;      // 光源位置の変換行列
    
  public:
 
    // コンストラクタ
    GgSimpleLight(void) { lm.loadIdentity(); }

    // デストラクタ
    virtual ~GgSimpleLight(void) {}
    
    // 光源パラメータの設定
    void setDiffuse(const GLfloat *diff) { setDiffuse(diff[0], diff[1], diff[2], diff[3]); }
    void setDiffuse(GLfloat r, GLfloat g, GLfloat b, GLfloat a = 1.0f) { ldiff[0] = r; ldiff[1] = g; ldiff[2] = b; ldiff[3] = a; }
    void setSpecular(const GLfloat *spec) { setSpecular(spec[0], spec[1], spec[2], spec[3]); }
    void setSpecular(GLfloat r, GLfloat g, GLfloat b, GLfloat a = 1.0f) { lspec[0] = r; lspec[1] = g; lspec[2] = b; lspec[3] = a; }
    void setAmbient(const GLfloat *amb) { setAmbient(amb[0], amb[1], amb[2], amb[3]); }
    void setAmbient(GLfloat r, GLfloat g, GLfloat b, GLfloat a = 1.0f) { lamb[0] = r; lamb[1] = g; lamb[2] = b; lamb[3] = a; }
    void setPosition(const GLfloat *pos) { setPosition(pos[0], pos[1], pos[2], pos[3]); }
    void setPosition(GLfloat x, GLfloat y, GLfloat z, GLfloat w = 1.0f) { lpos[0] = x; lpos[1] = y; lpos[2] = z; lpos[3] = w; }

    // 光源の位置の変換行列
    void loadModelviewMatrix(const GgMatrix &m) { lm.load(m); }
    void loadModelviewMatrix(const GLfloat *a) { lm.load(a); }
    
    // 光源の適用
    //    キューにまだ取り出していないデータが残っていれば，その uniform 変数に値を設定する
    virtual unsigned int use(const GLint *loc, unsigned int n) const
    {
      // 基底クラスの use() を呼び出して既に設定されている uniform 変数の数を得る
      //    loc: 変換行列の uniform 変数キュー
      //    n: 変換行列の uniform 変数キューに詰め込まれているデータ数
      //    i: 基底クラスでキューからデータを取り出したあとのキューの位置
      unsigned int i = GgLight::use(loc, n);
      
      if (i + 4 <= n) {
        // 光源の視点座標系での位置を求める
        GLfloat pos[4];
        lm.projection(pos, lpos);

        // uniform 変数に値を設定する
        glUniform4fv(loc[i + 0], 1, ldiff);
        glUniform4fv(loc[i + 1], 1, lspec);
        glUniform4fv(loc[i + 2], 1, lamb);
        glUniform4fv(loc[i + 3], 1, pos);
      }
      
      // i にはこのクラスで設定した uniform 変数の場所の数を加算する
      return i + 4;
    }
  };
  
  /*
  ** 材質
  **
  **    Phong の陰影付けに対応した材質
  **    拡散反射係数には GgPointMaterial の color を使う
  */
  class GgSimpleMaterial
    : public GgPointMaterial
  {
    GLfloat kspec[4]; // 鏡面反射係数
    GLfloat kamb[4];  // 環境光の反射係数
    GLfloat kshi;     // 輝き係数

  public:

    // デストラクタ
    virtual ~GgSimpleMaterial(void) {}

    // 材質の設定
    void setDiffuse(GLfloat r, GLfloat g, GLfloat b, GLfloat a = 1.0f)
    {
      setColor(r, g, b, a);
    }
    void setDiffuse(const GLfloat *diff)
    {
      setColor(diff);
    }
    void setSpecular(GLfloat r, GLfloat g, GLfloat b, GLfloat a = 1.0f)
    {
      kspec[0] = r;
      kspec[1] = g;
      kspec[2] = b;
      kspec[3] = a;
    }
    void setSpecular(const GLfloat *spec)
    {
      setSpecular(spec[0], spec[1], spec[2], spec[3]);
    }
    void setAmbient(GLfloat r, GLfloat g, GLfloat b, GLfloat a = 1.0f)
    {
      kamb[0] = r;
      kamb[1] = g;
      kamb[2] = b;
      kamb[3] = a;
    }
    void setAmbient(const GLfloat *amb)
    {
      setAmbient(amb[0], amb[1], amb[2], amb[3]);
    }
    void setShininess(GLfloat shi)
    {
      kshi = shi;
    }
    void setShininess(const GLfloat *shi)
    {
      kshi = *shi;
    }

    // 材質の使用
    virtual unsigned int use(const GLint *loc, unsigned int n) const
    {
      // 基底クラスの use() を呼び出して既に設定されている uniform 変数の数を得る
      //    loc: 変換行列の uniform 変数キュー
      //    n: 変換行列の uniform 変数キューに詰め込まれているデータ数
      //    i: 基底クラスでキューからデータを取り出したあとのキューの位置
      unsigned int i = GgPointMaterial::use(loc, n);
      
      // キューにまだ取り出していないデータが残っていれば
      if (i + 3 <= n)
      {
        // そのデータに対応する uniform 変数に値を設定する
        glUniform4fv(loc[i + 0], 1, kspec);
        glUniform4fv(loc[i + 1], 1, kamb);
        glUniform1f(loc[i + 2], kshi);
      }
      
      // i にはこのクラスで設定した uniform 変数の場所の数を加算する
      return i + 3;
    }
  };

  /*
  ** シェーダー
  **
  **    Phong の陰影付けモデルによる簡単な陰影付け
  */
  class GgSimpleShader
    : public GgPointShader
  {
    // 頂点の法線の attribute 変数の場所
    GLint nvLoc;

    // 光源
    GgLight *light;
    
    // シェーダに光源を結合する
    //    インスタンスに光源 l を設定して l の参照カウントをインクリメントする
    void bindLight(GgLight *l)
    {
      bindAttribute(light, l);
    }
    
    // シェーダに結合した光源を解放する
    //    結合している光源の参照カウンタをデクリメントして 0 になったら光源を破棄する
    void unbindLight(void)
    {
      unbindAttribute(light);
    }
    
  protected:
    
    // 光源の uniform 変数の場所
    GLint lLoc[64];   // キュー
    unsigned int nl;  // キューの長さ
    
  public:
    
    // コンストラクタ
    GgSimpleShader(const char *vert = "GgSimpleShader.vert", const char *frag = "GgSimpleShader.frag",
      const char *geom = 0, GLenum input = GL_TRIANGLES, GLenum output = GL_TRIANGLE_STRIP,
      int nvarying = 0, const char **varyings = 0);
    
    // コピーコンストラクタ
    GgSimpleShader(const GgSimpleShader &o)
      : GgPointShader(o)
    {
      nvLoc = o.nvLoc;
      bindLight(o.light);
      memcpy(lLoc, o.lLoc, sizeof lLoc);
      nl = o.nl;
    }
    
    // デストラクタ
    virtual ~GgSimpleShader(void)
    {
      unbindLight();
    }
    
    // シェーダに光源のインスタンス l を結合する
    void setLight(GgLight *l)
    {
      unbindLight();
      bindLight(l);
    }
    
    // 現在の光源を取得する
    GgLight *getLight(void) const
    {
      return light;
    }
    
    // シェーダを初期設定して attribute 変数の場所を取得する
    virtual unsigned int use(GLint *loc, unsigned int n) const;
  };
}

#endif
