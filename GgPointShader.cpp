/*
** 点群の描画
*/
#include "GgPointShader.h"

/*
    シェーダのクラスを派生する場合，派生クラスで使用するシェーダプログラムも，
    基底クラスで使用するシェーダプログラムから「派生」して作成する．
    基底クラスのシェーダの attribute/uniform 変数を派生クラスでも使用する場合は，
    派生クラスでも同じ変数名で宣言する必要がある．
    この GgPointShader クラスのシェーダプログラムの変数 pv, mc, kdiff は，
    このクラスを派生したクラスのシェーダプログラムにも存在しないといけない．
*/

using namespace gg;

GgPointShader::GgPointShader(const char *vert, const char *frag,
  const char *geom, GLenum input, GLenum output,
  int nvarying, const char **varyings)
  : GgShader(vert, frag, geom, input, output, nvarying, varyings)
{
  // 変換を初期化する
  transform = 0;
  
  // 材質を初期化する
  material = 0;
  
  // uniform 変数の場所のキューのポインタを初期化する
  nm = nk = 0;
  
  // プログラム名を得る
  GLuint program = getProgram();
  
  // 頂点の位置の attribute 変数の場所を得る
  pvLoc = glGetAttribLocation(program, "pv");
  
  // 変換行列の数がキューに収まるなら
  if (nm + 1 <= sizeof mLoc / sizeof mLoc[0])
  {
    // 変換行列の uniform 変数の場所を得る
    mLoc[nm++] = glGetUniformLocation(program, "mc");
  }
  
  // 材質の数がキューに収まるなら
  if (nk + 1 <= sizeof kLoc / sizeof kLoc[0])
  {
    // 点の色の uniform 変数の場所を得る
    kLoc[nk++] = glGetUniformLocation(program, "kdiff");
  }
}

unsigned int GgPointShader::use(GLint *loc, unsigned int n) const
{
  // 基底クラスの use() を呼び出して既に設定されている attribute 変数の数を得る
  unsigned int i = GgShader::use(loc, n);
  
  // このクラスのシェーダで使用する attribute 変数の場所を追加する
  if (i < n) loc[i] = pvLoc;

  // 変換行列の uniform 変数に値を設定する
  getTransform()->use(mLoc, nm);
  
  // 材質の uniform 変数に値を設定する
  getMaterial()->use(kLoc, nk);
  
  // i にはこのクラスで追加した attribute 変数の場所の数が加算されている
  return i + 1;
}
