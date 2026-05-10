const path = require("path");
const fs = require("fs");
const puppeteer = require("puppeteer");

async function fetchContestData(contestId){
    if(!contestId) return;
    const browser = await puppeteer.launch({
        headless : true,
    });
    const page = await browser.newPage();

    await page.goto("https://game.mahjongsoul.com/index.html");
    await page.waitForFunction(() => window.app && app.NetAgent && app.NetAgent.sendReq2Lobby, { timeout: 60000 });

    const result = await page.evaluate(async (contestId) =>{
        function sleep(msec){
            return new Promise((resolve) => setTimeout(resolve,msec));
        }
        function getContestDetail(uniqueId){
            return new Promise((resolve) =>{
                app.NetAgent.sendReq2Lobby(
                    "Lobby",
                    "enterCustomizedContest",
                    { unique_id : uniqueId},
                    (error, contestDetail) => resolve(contestDetail)
                );
            });
        }

        async function getContestRecords(uniqueid){
            let uuidArray = [];
            for(let i = 20;; i += 20){
                const contestRecords = await new Promise((resolve) =>{
                    app.NetAgent.sendReq2Lobby(
                        "Lobby",
                        "fetchCustomizedContestGameRecords",
                        { unique_id : uniqueid, last_index : i },
                        (error, data) => resolve(data)
                    );
                });
                if(!contestRecords || contestRecords.record_list.length === 0){
                    break;
                }
                for(const record of contestRecords.record_list){
                    uuidArray.push(record.uuid);
                }
                
                await sleep(500);
            }
            return uuidArray;
        }
        
        const contestInfo = await new Promise((resolve) => {
            app.NetAgent.sendReq2Lobby(
                "Lobby",
                "fetchCustomizedContestByContestId",
                { contest_id : contestId },
                (error, data) => resolve(data)
            );
        });

        const uniqueId = contestInfo.contest_info.unique_id;

        const detail = await getContestDetail(uniqueId);
        const records = await getContestRecords(uniqueId);

        return { contestInfo, detail, records };
    }, contestId);

    fs.writeFileSync(
        `majsoul_contest_${contestId}_info.json`,
        JSON.stringify(result, null, 2)
    );

    console.log("データ取得完了:", result);

    async function fetchPaifu(uuid){
        const paifu = await page.evaluate(async (uuid) => {
            return new Promise((resolve, reject) =>{
                try{
                    app.NetAgent.sendReq2Lobby(
                        "Lobby",
                        "fetchGameRecord",
                        {
                            game_uuid: uuid,
                            client_version_string: GameMgr.Inst.getClientVersion()
                        },
                        (err, gameRecord) => {
                            if(err){
                                reject(err);
                                return;
                            }
                            resolve(gameRecord);
                        }
                    );
                } catch (e){
                    reject(e);
                }
            });
        }, uuid);
        const dir = path.join(__dirname, "paifu");
        const filePath = path.join(dir,`majsoul_paifu_${uuid}.json`)
        fs.promises.writeFile(filePath, JSON.stringify(paifu, null, 2), "utf8");

        console.log(`牌譜を保存しました: ${filePath}`);
        return;
    }

    for(const uuid of result.records){
        await fetchPaifu(uuid);
    }

    await browser.close();
    return;
}

fetchContestData(452012);