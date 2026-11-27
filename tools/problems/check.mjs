import { readFileSync, readdirSync, statSync, writeFileSync } from 'node:fs';
import { dirname, join, relative, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';

const root = resolve(dirname(fileURLToPath(import.meta.url)), '..', '..');
const fix = process.argv.includes('--fix');
const showTags = process.argv.includes('--tags');
const rowPattern = /^\| \[(CSES|Codeforces|LeetCode|Library Checker) ([0-9A-Za-z_]+) · ([^\]]+)\]\(([^)]+)\) \| ([^|]*) \|/;

function readmes(directory) {
  const found = [];
  for (const name of readdirSync(directory)) {
    const path = join(directory, name);
    if (statSync(path).isDirectory()) found.push(...readmes(path));
    else if (name === 'README.md') found.push(path);
  }
  return found;
}

function decode(value) {
  return value
    .replaceAll('&amp;', '&')
    .replaceAll('&#39;', "'")
    .replaceAll('&quot;', '"')
    .replaceAll('&lt;', '<')
    .replaceAll('&gt;', '>')
    .trim();
}

async function loadCses() {
  const html = await (await fetch('https://cses.fi/problemset/')).text();
  const tasks = new Map();
  let section = '';
  for (const match of html.matchAll(/<h2>([^<]+)<\/h2>|href="\/problemset\/task\/(\d+)\/?">([^<]+)</g)) {
    if (match[1]) section = decode(match[1]);
    else tasks.set(match[2], { title: decode(match[3]), level: section, tags: [] });
  }
  return tasks;
}

async function loadCodeforces() {
  const body = await (await fetch('https://codeforces.com/api/problemset.problems')).json();
  if (body.status !== 'OK') throw new Error('Codeforces API failed');
  const problems = new Map();
  for (const p of body.result.problems) {
    problems.set(`${p.contestId}${p.index}`, { title: p.name, level: p.rating ? String(p.rating) : 'unrated', tags: p.tags });
  }
  return problems;
}

async function loadLeetCode(slug) {
  const query = 'query q($s: String!) { question(titleSlug: $s) { questionFrontendId title difficulty isPaidOnly topicTags { name } } }';
  for (let attempt = 0; attempt < 4; attempt++) {
    const response = await fetch('https://leetcode.com/graphql', {
      method: 'POST',
      headers: { 'Content-Type': 'application/json', 'User-Agent': 'Mozilla/5.0' },
      body: JSON.stringify({ query, variables: { s: slug } }),
    });
    if (response.ok) {
      const question = (await response.json()).data?.question;
      if (!question) return null;
      return {
        id: question.questionFrontendId,
        title: question.title,
        level: question.difficulty,
        paid: question.isPaidOnly,
        tags: question.topicTags.map((t) => t.name),
      };
    }
    await new Promise((r) => setTimeout(r, 1500 * (attempt + 1)));
  }
  throw new Error(`LeetCode request failed for ${slug}`);
}

async function loadLibraryChecker() {
  const repository = 'https://raw.githubusercontent.com/yosupo06/library-checker-problems/master';
  const tree = await (await fetch('https://api.github.com/repos/yosupo06/library-checker-problems/git/trees/master?recursive=1', {
    headers: { 'User-Agent': 'problem-link-checker' },
  })).json();
  const folders = new Map();
  for (const entry of tree.tree ?? []) {
    const match = entry.path.match(/^([^/]+)\/([^/]+)\/info\.toml$/);
    if (match) folders.set(match[2], match[1]);
  }
  return async (name) => {
    const category = folders.get(name);
    if (!category) return null;
    const info = await (await fetch(`${repository}/${category}/${name}/info.toml`)).text();
    const title = info.match(/^title\s*=\s*['"](.+)['"]/m)?.[1];
    return title ? { title, level: category, tags: [] } : null;
  };
}

const cses = await loadCses();
const codeforces = await loadCodeforces();
const libraryChecker = await loadLibraryChecker();
const leetcode = new Map();
const errors = [];
let checked = 0;

for (const file of readmes(join(root, 'topics')).sort()) {
  const lines = readFileSync(file, 'utf8').split('\n');
  let changed = false;
  for (let i = 0; i < lines.length; i++) {
    const match = lines[i].match(rowPattern);
    if (!match) continue;
    const [, site, id, title, url, levelCell] = match;
    const where = `${relative(root, file)}:${i + 1}`;
    let meta;
    if (site === 'CSES') {
      meta = cses.get(id);
      if (url !== `https://cses.fi/problemset/task/${id}`) errors.push(`${where} CSES ${id}: url ${url}`);
    } else if (site === 'Codeforces') {
      meta = codeforces.get(id);
      const parts = id.match(/^(\d+)([A-Z]\d?)$/);
      if (!parts || url !== `https://codeforces.com/problemset/problem/${parts[1]}/${parts[2]}`) {
        errors.push(`${where} Codeforces ${id}: url ${url}`);
      }
    } else if (site === 'Library Checker') {
      if (url !== `https://judge.yosupo.jp/problem/${id}`) errors.push(`${where} Library Checker ${id}: url ${url}`);
      meta = await libraryChecker(id);
    } else {
      const slug = url.match(/^https:\/\/leetcode\.com\/problems\/([a-z0-9-]+)\/$/)?.[1];
      if (!slug) {
        errors.push(`${where} LeetCode ${id}: url ${url}`);
        continue;
      }
      if (!leetcode.has(slug)) {
        leetcode.set(slug, await loadLeetCode(slug));
        await new Promise((r) => setTimeout(r, 250));
      }
      meta = leetcode.get(slug);
      if (meta && meta.id !== id) errors.push(`${where} LeetCode ${id}: the slug is problem ${meta.id}`);
      if (meta?.paid) errors.push(`${where} LeetCode ${id}: premium-only problem`);
    }
    checked++;
    if (!meta) {
      errors.push(`${where} ${site} ${id}: not found`);
      continue;
    }
    if (meta.title.trim() !== title) errors.push(`${where} ${site} ${id}: title is "${meta.title}", README says "${title}"`);
    if (showTags) console.log(`${site} ${id} · ${meta.title} [${meta.level}] ${meta.tags.join(', ')}`);
    if (levelCell.trim() !== meta.level) {
      if (fix) {
        lines[i] = lines[i].replace(`| ${levelCell} |`, `| ${meta.level} |`);
        changed = true;
      } else {
        errors.push(`${where} ${site} ${id}: level is "${meta.level}", README says "${levelCell.trim()}"`);
      }
    }
  }
  if (changed) writeFileSync(file, lines.join('\n'));
}

for (const error of errors) console.error(error);
console.log(`checked ${checked} problem links, ${errors.length} problem(s)`);
process.exit(errors.length ? 1 : 0);
