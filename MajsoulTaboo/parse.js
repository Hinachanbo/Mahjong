const fs = require('fs');

// -----------------------------
// 再帰的に isEnd のノードを収集
// -----------------------------
function collectEndNodes(node, results = []) {
  if (node.isEnd) results.push(node.str);
  if (node.childs) {
    for (const key in node.childs) {
      collectEndNodes(node.childs[key], results);
    }
  }
  return results;
}

// -----------------------------
// 1. JSONファイルから読み込む
// -----------------------------
const treeZichuan = JSON.parse(fs.readFileSync('tree_zixulie.json', 'utf8'));

// -----------------------------
// 2. isEnd のノードを抽出
// -----------------------------
const endNodes = collectEndNodes(treeZichuan.tree);

// -----------------------------
// 3. 別JSONファイルに保存
// -----------------------------
fs.writeFileSync('tree_zixulie_endNodes.json', JSON.stringify(endNodes, null, 2), 'utf8');

console.log('isEndノードを抽出して保存しました:', endNodes.length);
