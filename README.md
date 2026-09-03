# tfb

## 1. 概要

OpenGL の Transform Feedback 機能を用いて、バーテックスシェーダの計算結果を直接頂点バッファオブジェクト (VBO) に書き戻すことで、GPU 単独で頂点属性（粒子の位置・速度など）を更新・アニメーションさせるサンプルプログラムです。

本リポジトリには 2 つのビルドターゲットが含まれています：
- **`tfb1`**: 基本的な Transform Feedback の仕組みを解説したプログラム（初期版）
- **`tfb`**: Transform Feedback とオブジェクト指向的な設計を組み合わせ、複数の粒子属性を管理するプログラム（オブジェクト指向化版）

本プログラムは、以下のブログ記事の解説のために提供されています。

- [Transform Feedback の利用](https://tokoik.github.io/blog/2011/11/21/glsl.html)
- [Transform Feedback メモ](https://tokoik.github.io/blog/2011/08/18/memo.html)


## 動作環境

- CMake 3.22 以上
- C++17 に対応した C++ コンパイラ (MSVC, GCC, Clang など)
- OpenGL 3.0 以上、または `GL_EXT_transform_feedback` 拡張をサポートする GPU
- 依存ライブラリ: GLEW, FreeGLUT (CMake の FetchContent により自動取得されます)

## ビルド手順

### Windows (Visual Studio)

```powershell
cmake -B build
cmake --build build --config Release
```

### Linux / macOS

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

## 起動方法

ビルド完了後、実行ファイルと同じディレクトリに必要なシェーダファイルが自動的にコピーされます。

### Windows

```powershell
# 基本版
.\build\Release\tfb1.exe

# オブジェクト指向化版
.\build\Release\tfb.exe
```

### Linux / macOS

```bash
# 基本版
./build/tfb1

# オブジェクト指向化版
./build/tfb
```

## 操作方法

- **マウス左ドラッグ**: トラックボールによる視点の回転
- **q / Q / Esc**: プログラムの終了

## プログラムの解説

1. **Transform Feedback バッファの設定**:
   - `glTransformFeedbackVaryings()` を使用して、シェーダプログラムのリンク前にフィードバック対象となる varying 変数（`position`, `velocity` 等）を指定します。
2. **ダブルバッファリング**:
   - 2 組の頂点バッファオブジェクト (VBO) を用意し、一方を頂点属性として入力（描画用）に使い、もう一方を `glBindBufferBase(GL_TRANSFORM_FEEDBACK_BUFFER, ...)` で出力先に設定します。フレームごとにこの役割を反転させて連続的なアニメーションを実現します。
3. **GPU による数値計算**:
   - 頂点の物理運動（速度・加速度の積分や境界判定）をすべてバーテックスシェーダ内で実行し、CPU へのデータ読み出しを行わずに高速に処理します。
