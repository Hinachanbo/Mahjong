import json
import csv
import glob # 正規表現を用いたファイル検索

rows = []

for file in glob.glob("paifu/*.txt"):
    with open(file) as f:
        data = json.load(f)
    
    points = [0,0,0] # 白いおさら収支
    accounts = sorted(data["head"]["accounts"], key=lambda x: x["seat"]) # 各プレイヤーの要素は辞書で表現
    nicknames = [p["nickname"] for p in accounts] # seat0~2の順番にプレイヤー名が入った配列

    result = data["head"]["result"]["players"]
    rank = [p["seat"] for p in result] # 1~3位の順にseat番号が入った配列
    seat_rank = [0,0,0]
    for i,seat in enumerate(rank):
        seat_rank[seat] = i+1

    for i in range(3):
        points[i] += 5*(2-seat_rank[i])

    # 白は5z

    for action in data["data"]["data"]["actions"]:
        if action["type"] == 1 and action["result"]["name"] == ".lq.RecordHule":
            deal = -1 # 放銃者 seat番号0~2で指し、3はツモを指す

            record = action["result"]["data"]

            neg = [i for i,s in enumerate(record["delta_scores"]) if s < 0]

            if len(neg) == 1:
                deal = neg[0]
            else:
                deal = 3

            for hule in record["hules"]:
                winner = hule["seat"]
                count = 0
                count += hule["hand"].count("5z")
                if hule["hu_tile"] == "5z":
                    count += 1
                for m in hule.get("ming", []):
                    count += m.count("5z")
                
                points[winner] += count
                
                if deal == 3:
                    for i in range(3):
                        if winner == i:
                            continue
                        points[i] -= count/2
                else:
                    points[deal] -= count
    
    for i in range(3):
        rows.append({
            "player": nicknames[i],
            "rank": seat_rank[i],
            "point": points[i]
        })

with open("result.csv","w",newline="",encoding="utf-8") as f:
    writer = csv.DictWriter(f,["player","rank","point"])
    writer.writeheader()
    writer.writerows(rows)

# 順位表作成
import pandas as pd

df = pd.read_csv("result.csv")

summary = df.groupby("player").agg(
    point_sum=("point","sum"),
    games=("rank","count"),
    first=("rank", lambda x: (x==1).sum()),
    second=("rank", lambda x: (x==2).sum()),
    third=("rank", lambda x: (x==3).sum())
)

summary = summary.sort_values("point_sum", ascending=False)
summary["rank"] = summary["point_sum"].rank(method="min", ascending=False).astype(int)
summary = summary.reset_index()
summary = summary[["rank","player","point_sum","games","first","second","third"]]
summary.to_csv("ranking.csv", index=False)