import json
from collections import Counter
import glob
import os

yaku_dict = {
    1: "門前清自摸和",
    2: "立直",
    3: "槍槓",
    4: "嶺上開花",
    5: "海底摸月",
    6: "河底撈魚",
    7: "役牌白",
    8: "役牌發",
    9: "役牌中",
    10: "役牌:自風牌",
    11: "役牌:場風牌",
    12: "断幺九",
    13: "一盃口",
    14: "平和",
    15: "混全帯幺九",
    16: "一気通貫",
    17: "三色同順",
    18: "ダブル立直",
    19: "三色同刻",
    20: "三槓子",
    21: "対々和",
    22: "三暗刻",
    23: "小三元",
    24: "混老頭",
    25: "七対子",
    26: "純全帯幺九",
    27: "混一色",
    28: "二盃口",
    29: "清一色",
    30: "一発",
    31: "ドラ",
    32: "赤ドラ",
    33: "裏ドラ",
    34: "抜きドラ",
    35: "天和",
    36: "地和",
    37: "大三元",
    38: "四暗刻",
    39: "字一色",
    40: "緑一色",
    41: "清老頭",
    42: "国士無双",
    43: "小四喜",
    44: "四槓子",
    45: "九蓮宝燈",
    47: "純正九蓮宝燈",
    48: "四暗刻単騎",
    49: "国士無双十三面待ち",
    50: "大四喜"
}

"""
牌譜ファイルからデータ抽出
"""

counter = Counter()

paifu_folder = "paifu"
file_list = glob.glob(os.path.join(paifu_folder,"*.json"))
print(file_list)

for file_path in file_list:
    with open(file_path, encoding="utf-8") as f:
        data = json.load(f)

    actions = data["data"]["data"]["actions"]

    for act in actions:
        if act.get("result", {}).get("name") == ".lq.RecordHule":
            hules = act["result"]["data"].get("hules", [])
            for hule in hules:
                fans = hule.get("fans", [])
                for fan in fans:
                    # id で集計したい場合
                    role = yaku_dict.get(fan["id"], f"unknown_{fan['id']}")
                    counter[role] += fan["val"]

print("役の出現回数:")
for role, val in counter.items():
    print(f"{role}: {val}")

"""
スプレッドシートを自動更新
"""

import gspread
from google.oauth2.service_account import Credentials
from collections import Counter

# サービスアカウント JSON
SCOPES = ["https://www.googleapis.com/auth/spreadsheets"]
creds = Credentials.from_service_account_file("service_account.json", scopes=SCOPES)
gc = gspread.authorize(creds)

# スプレッドシートを開く
#spreadsheet = gc.open("test")
spreadsheet_id = "1YbRCzGC5i_3QyAbnJuDkT8ERbsEv2MBzZBo6umPiOI8"
spreadsheet = gc.open_by_key(spreadsheet_id)
worksheet = spreadsheet.sheet1  # 1枚目のシートを使用

# ヘッダを書き込む
worksheet.update(values=[["役", "出現回数"]], range_name="A1:B1")

# データを書き込む
data = [[name, count] for name, count in counter.items()]
worksheet.update(f"A2:B{len(data)+1}", data)