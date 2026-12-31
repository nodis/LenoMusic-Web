// 静态交叉检查：前端与后端接口/元素一致性、向导 JSON、页面脚本语法。
// 用法：node test/qa_static.js   （退出码 0 = 全部通过）
'use strict';
const fs = require('fs');
const path = require('path');
const ROOT = path.resolve(__dirname, '..');
let fail = 0;
function ok(cond, label, detail) {
  console.log((cond ? 'PASS ' : 'FAIL ') + label + (detail ? ' :: ' + detail : ''));
  if (!cond) fail++;
}
function read(p) { return fs.readFileSync(path.join(ROOT, p), 'utf8'); }

// 1) 前端接口路径都能在后端路由里找到
const html = read('public/index.html');
const app = read('server/app.leno');
const routes = new Set();
for (const m of app.matchAll(/r(?:get|post)\(app,\s*"([^"]+)"/g)) routes.add(m[1]);
for (const m of app.matchAll(/http\.(?:get|post)\(app,\s*(?:GATEWAY_PREFIX\s*\+\s*)?["']([^"']+)["']/g)) routes.add(m[1]);
const calls = new Set();
for (const m of html.matchAll(/\b(?:api|post|U)\(\s*['"`](\/api\/[^'"`?]+)/g)) {
  const p = m[1].replace(/\$\{[^}]*\}/g, '').replace(/\/$/, '');
  if (!p.includes('${')) calls.add(p);
}
const missingApi = [...calls].filter(p => !routes.has(p) && ![...routes].some(r => p.startsWith(r + '/')));
ok(missingApi.length === 0, '前端接口路径均有后端路由', missingApi.join(', ') || (calls.size + ' paths'));

// 2) 前端 $('id') 引用的静态元素都存在
const refIds = new Set([...html.matchAll(/\$\('([A-Za-z0-9_-]+)'\)/g)].map(m => m[1]));
const htmlIds = new Set([...html.matchAll(/\bid="([A-Za-z0-9_-]+)"/g)].map(m => m[1]));
const missingIds = [...refIds].filter(i => !htmlIds.has(i));
ok(missingIds.length === 0, '前端 $() 引用的元素 id 均存在', missingIds.join(', ') || (refIds.size + ' ids'));

// 3) 页面脚本语法（<script> 块交给 Function 解析）
const scripts = [...html.matchAll(/<script>([\s\S]*?)<\/script>/g)].map(m => m[1]);
let jsErr = '';
try { new Function(scripts.join('\n')); } catch (e) { jsErr = e.message; }
ok(jsErr === '', 'index.html 内联脚本语法通过', jsErr);

// 4) 向导 JSON 可解析 + 端口字段规则能通过合法端口、拦下非法端口
for (const wf of ['fnos/wizard/install', 'fnos/wizard/config', 'fnos/wizard/upgrade', 'fnos/wizard/uninstall']) {
  let j = null, err = '';
  try { j = JSON.parse(read(wf)); } catch (e) { err = e.message; }
  ok(j !== null && Array.isArray(j), 'JSON 解析 ' + wf, err);
  if (!j || !Array.isArray(j)) continue;
  const items = j.flatMap(s => s.items || []);
  const badMinMax = items.flatMap(it => it.rules || []).filter(r => r.min !== undefined || r.max !== undefined);
  ok(badMinMax.length === 0, '向导 ' + wf + ' 未用 min/max（fnOS 上按字符串长度校验）', badMinMax.length ? JSON.stringify(badMinMax) : '');
  const pf = items.find(i => i.field === 'wizard_port');
  if (pf) {
    const pat = new RegExp(pf.rules.find(r => r.pattern).pattern);
    const allowEmpty = wf.endsWith('/config');
    ok(pat.test('18333') && pat.test('1024') && pat.test('65535') && pat.test('5833'), wf + ' 端口正则接受合法值');
    ok(!pat.test('1023') && !pat.test('65536') && !pat.test('abc') && !pat.test('01024'), wf + ' 端口正则拒绝非法值');
    ok(allowEmpty ? pat.test('') : !pat.test(''), wf + (allowEmpty ? ' 允许留空' : ' 必填'));
  }
}

// 5) shell 脚本 LF 行尾（Linux 上 CRLF 会让 #!/bin/sh 失效）
for (const f of ['fnos/cmd/main', 'fnos/cmd/install_callback', 'fnos/cmd/config_callback', 'fnos/cmd/upgrade_callback', 'fnos/wizard/install', 'fnos/wizard/config', 'fnos/wizard/upgrade']) {
  ok(!read(f).includes('\r\n'), 'LF 行尾 ' + f);
}

console.log(fail === 0 ? '\nQA STATIC OK' : '\nQA STATIC FAILED: ' + fail);
process.exit(fail === 0 ? 0 : 1);
