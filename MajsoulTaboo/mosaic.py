import cv2

def get_xy(event, x, y, flags, param):
    if event == cv2.EVENT_LBUTTONDOWN:
        print(f"座標: ({x}, {y})")
def get_location(str):
    img = cv2.imread(str)
    cv2.imshow('Image', img)
    cv2.setMouseCallback('Image', get_xy)
    cv2.waitKey(0)
    cv2.destroyAllWindows()


def black(str,str2):
    # 画像読み込み
    img = cv2.imread(str)
    if img is None:
        raise FileNotFoundError("画像が見つかりません")
    n = int(input("黒塗りエリアの数: "))

    for i in range(n):
        # 黒塗りをかけたい範囲を指定（x, y, w, h）
        print(f"[{i+1}番目のエリア]")
        x = int(input("左上のx座標: "))
        y = int(input("左上のy座標: "))
        x2 = int(input("右下のx座標: "))
        y2 = int(input("右下のy座標: "))
    
         # 黒塗り
        img[y:y2, x:x2] = (0, 0, 0)

    # 保存
    cv2.imwrite(str2, img)
    


def mosaic(str,str2):
    # 画像読み込み
    img = cv2.imread(str)
    if img is None:
        raise FileNotFoundError("画像が見つかりません")
    n = int(input("モザイクエリアの数: "))

    for i in range(n):
        # モザイクをかけたい範囲を指定（x, y, w, h）
        print(f"[{i+1}番目のエリア]")
        x = int(input("左上のx座標: "))
        y = int(input("左上のy座標: "))
        x2 = int(input("右下のx座標: "))
        y2 = int(input("右下のy座標: "))
    
        w = x2-x
        h = y2-y
    
        roi = img[y:y+h, x:x+w]

        # モザイク処理（縮小して拡大）
        roi = cv2.resize(roi, (16, 16), interpolation=cv2.INTER_LINEAR)
        roi = cv2.resize(roi, (w, h), interpolation=cv2.INTER_NEAREST)
        # 元画像に戻す
        img[y:y+h, x:x+w] = roi

    # 保存
    cv2.imwrite(str2, img)

str = "example.png"
str2 = "black.png"
black(str,str2)