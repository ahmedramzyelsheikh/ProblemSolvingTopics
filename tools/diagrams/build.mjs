import { mkdirSync, readdirSync, writeFileSync } from 'node:fs';
import { dirname, join, resolve } from 'node:path';
import { fileURLToPath, pathToFileURL } from 'node:url';

const here = dirname(fileURLToPath(import.meta.url));
const root = resolve(here, '..', '..');
const specsDirectory = join(here, 'specs');

let count = 0;
for (const file of readdirSync(specsDirectory).filter((name) => name.endsWith('.mjs')).sort()) {
  const module = await import(pathToFileURL(join(specsDirectory, file)).href);
  for (const [relativePath, content] of Object.entries(module.default)) {
    const target = join(root, relativePath);
    mkdirSync(dirname(target), { recursive: true });
    writeFileSync(target, content);
    count++;
  }
}
console.log(`generated ${count} diagrams`);
