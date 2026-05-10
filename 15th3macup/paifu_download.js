async function paifu() {

    let input = prompt("UUID を入力（複数可）");
    if (!input) return;

    // 文字列からUUID抽出
    let uuids = input
        .replace(/["']/g, "")   // " を削除
        .split(/[\s,]+/)        // カンマ or 改行区切り
        .filter(v => v);

    const pbWrapper = net.ProtobufManager.lookupType(".lq.Wrapper");
    const pbGameDetailRecords = net.ProtobufManager.lookupType(".lq.GameDetailRecords");

    function sleep(ms) {
    return new Promise(resolve => setTimeout(resolve, ms));
    }

    function parseRecords(gameDetailRecords, json) {
        try {
            if (gameDetailRecords.version == 0) {
                for (let i in gameDetailRecords.records) {
                    const record = pbWrapper.decode(gameDetailRecords.records[i]);
                    const pb = net.ProtobufManager.lookupType(record.name);
                    const data = JSON.parse(JSON.stringify(pb.decode(record.data)));
                    json.records[i] = {name: record.name, data: data};
                }
            }
            else if (gameDetailRecords.version == 210715) {
                for (let i in gameDetailRecords.actions) {
                    if (gameDetailRecords.actions[i].type == 1) {
                        const record = pbWrapper.decode(gameDetailRecords.actions[i].result);
                        const pb = net.ProtobufManager.lookupType(record.name);
                        const data = JSON.parse(JSON.stringify(pb.decode(record.data)));
                        json.actions[i].result = {name: record.name, data: data};
                    }
                }
            }
        }
        catch (e) {
            console.log(e);
        }
        return json;
    }

    async function fetchData(url) {
        const response = await fetch(url);
        const arrayBuffer = await response.arrayBuffer();
        return new Uint8Array(arrayBuffer);
    }

    function download(data, uuid) {
        let a = document.createElement("a");
        a.href = URL.createObjectURL(
            new Blob([JSON.stringify(data, null, "  ")],
            {type: "text/plain"}));
        a.download = "mahjongsoul_paifu_" + uuid + ".txt";
        a.style.display = "none";
        document.body.appendChild(a);
        a.click();
        document.body.removeChild(a);
    }

    async function fetchOne(uuid) {

        return new Promise((resolve) => {

            app.NetAgent.sendReq2Lobby(
                "Lobby",
                "fetchGameRecord",
                {game_uuid: uuid, client_version_string: GameMgr.Inst.getClientVersion()},
                async function(error, gameRecord) {

                    if (gameRecord.data == "") {
                        gameRecord.data = await fetchData(gameRecord.data_url);
                    }

                    const gameDetailRecordsWrapper = pbWrapper.decode(gameRecord.data);
                    const gameDetailRecords = pbGameDetailRecords.decode(gameDetailRecordsWrapper.data);

                    let gameDetailRecordsJson = JSON.parse(JSON.stringify(gameDetailRecords));
                    gameDetailRecordsJson = parseRecords(gameDetailRecords, gameDetailRecordsJson);

                    gameRecord.data = "";

                    let gameRecordJson = JSON.parse(JSON.stringify(gameRecord));
                    gameRecordJson.data = {name: gameDetailRecordsWrapper.name, data: gameDetailRecordsJson};

                    download(gameRecordJson, uuid);

                    resolve();
                }
            );

        });
    }

    for (const uuid of uuids) {
        await fetchOne(uuid);
        await sleep(800 + Math.random()*500);
    }
}