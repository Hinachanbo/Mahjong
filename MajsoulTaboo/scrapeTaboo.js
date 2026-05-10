(function downloadTaboo() {
  // 関数も含めてオブジェクトを JS コード化
  function serializeWithFunctions(obj, objName = "app.Taboo") {
    let code = `${objName} = {\n`;
    for (const [k, v] of Object.entries(obj)) {
      if (typeof v === "function") {
        code += `  ${k}: ${v.toString()},\n`;
      } else {
        code += `  ${k}: ${JSON.stringify(v, null, 2)},\n`;
      }
    }
    code += "};\n";
    return code;
  }

  // シリアライズ
  const tabooJs = serializeWithFunctions(app.Taboo);

  // Blob にしてダウンロード
  const blob = new Blob([tabooJs], { type: "application/javascript" });
  const url = URL.createObjectURL(blob);
  const a = document.createElement("a");
  a.href = url;
  a.download = "taboo.js"; // ダウンロードファイル名
  a.click();
  URL.revokeObjectURL(url);

  console.log("taboo.js をダウンロードしました。");
})();
