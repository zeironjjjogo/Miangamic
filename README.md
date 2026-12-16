# Miangamic
Miangamicは.txtファイルから改行区切りでテキストオブジェクトを生成するAviutl2用汎用プラグインです。

## 注意事項
* このプラグインを使用し発生した、いかなる損害にも製作者は責任を負いかねます。自己責任でご利用ください。<br>
詳しくは[LICENSE](https://github.com/zeironjjjogo/Miangamic/blob/main/LICENSE)をご覧ください。

## 使い方
1. テキストファイルを用意します。一行につき一つのオブジェクトが生成されます。一つのオブジェクトに改行を含めたい場合は半角`\n`で改行になります。
```text:例
1つ目のオブジェクト
2つ目のオブジェクト\n2つ目のオブジェクトの2行目
3つ目のオブジェクト\n3つ目のオブジェクトの2行目\n3つ目のオブジェクトの3行目
```

> [!NOTE]
> UTF-8で保存してください。それ以外で保存すると文字化けが発生します。

### とりあえずテキストを挿入したいとき
2. テキストを挿入したいレイヤーに「テキスト」オブジェクトで幅を確保してください。
3. 「テキスト」オブジェクトを"選択して"、右クリック、「`プラグイン -> [Miangamic] 置き換え一括挿入`」を選択。<br>
4へ...

### 一括でテキストのスタイルも決めたいとき
2. テキストを挿入したいレイヤーにスタイルを設定した「テキスト」オブジェクトで幅を確保してください。
3. 「テキスト」オブジェクトを"選択して"、右クリック、「`プラグイン -> [Miangamic] 置き換え一括挿入（エイリアス継承）`」を選択。<br>
4へ...

4. 挿入したいテキストが書かれた.txtファイルを選択。

### 例
![example.png](./example.png)

## 使わせていただいたもの
[AviUtl2 ExEdit Plugin SDK](https://spring-fragrance.mints.ne.jp/aviutl/)
<details>
<summary>License</summary>

```text
---------------------------------
AviUtl ExEdit2 Plugin SDK License
---------------------------------

The MIT License

Copyright (c) 2025 Kenkun

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in
all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
THE SOFTWARE.
```

</details>
<br>

[aviutl2-cli](https://github.com/sevenc-nanashi/aviutl2-cli)
<details>
<summary>License</summary>

```text
MIT License

Copyright (c) 2026 Nanashi. <sevenc7c.com>

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

</details>

## 製作者
zeironjj_jogo<br>
X/Twitter: @zeironjj_jogo

## 余談
Miangamic / Միանգամից (IPA: [miɑŋɡɑˈmít͡sʰ]) はアルメニア語で「一度に」という意味の副詞です。
