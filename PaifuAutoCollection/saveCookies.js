const fs = require("fs");
const path = require("path");
const puppeteer = require("puppeteer");

(async () => {
    const browser = await puppeteer.launch({ 
        headless: false
    });

    const page = await browser.newPage();
    await page.goto("https://game.mahjongsoul.com/index.html", { waitUntil: "networkidle2" });

    console.log("手動でログインしてください。ログイン完了したら Enter を押してください。");
    
    // Enter キーを押すまで待機
    process.stdin.resume();
    process.stdin.on("data", async () => {
        const cookies = await page.cookies();
        const cookiePath = path.join(__dirname, "cookies.json");
        fs.writeFileSync(cookiePath, JSON.stringify(cookies, null, 2));
        console.log("✅ Cookie を保存しました:", cookiePath);

        await browser.close();
        process.exit(0);
    });
})();
