# 電腦視覺實作

兩組影像處理課程實驗。第一組從單一種子點找出相近顏色的連通區域，第二組從不同光源下的影像估計物體表面資訊。

## 1. 區域擴張與顏色空間

[RGB 程式](magic-wand/rgb/main.cpp) 與 [HSV 程式](magic-wand/hsv/main.cpp) 各自使用 C++ 和 OpenCV。以堆疊管理待檢查的像素，從種子點向上、下、左、右擴張，使用顏色向量的餘弦相似度與通道差距決定保留範圍。相似度門檻設定為 0.95。

| RGB 版本 | HSV 版本 |
| --- | --- |
| ![RGB 選區](magic-wand/rgb/output.jpg) | ![HSV 選區](magic-wand/hsv/output.jpg) |

重現時請分開編譯兩個 `main.cpp`，連結 OpenCV，再依終端提示輸入自行準備的圖片、有效種子座標與通道容許差。程式會在工作目錄寫入 `output.jpg`，請在空白目錄執行以保留舊結果。原稿仍須處理黑色像素的零向量和越界座標。

## 2. 光度立體法與網格輸出

[Notebook](photometric-stereo/main.ipynb) 使用 NumPy 矩陣運算與 OpenCV，依光源位置及像素值估計反照率、表面法向量，再輸出影像與 Wavefront OBJ。以下數量由留存的 OBJ 逐行計算。

| 範例 | 頂點 | 三角面 | 輸出 |
| --- | ---: | ---: | --- |
| 兔子 | 14,400 | 28,322 | [法向量](photometric-stereo/bunny/Orientation.png) · [反照率](photometric-stereo/bunny/albedo.png) · [網格](photometric-stereo/bunny/bunny.obj) |
| 茶壺 | 22,344 | 44,070 | [法向量](photometric-stereo/teapot/Orientation.png) · [反照率](photometric-stereo/teapot/albedo.png) · [網格](photometric-stereo/teapot/teapot.obj) |

備份只有輸出和程式，缺少原始光源座標及 BMP 輸入。原稿第六個影像變數重複讀取了第五張，網格高度直接取自縮放後的反照率。這些網格用於視覺化，不能作為幾何精度或實際深度的證據。
