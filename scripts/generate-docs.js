const fs = require('fs');
const path = require('path');

const SRC_DIR = path.join(process.cwd(), 'js');
const DOCS_DIR = path.join(process.cwd(), 'docs');
const OUT_DIR = path.join(DOCS_DIR, 'js');

function ensureDir(dir) {
  if (!fs.existsSync(dir)) {
    fs.mkdirSync(dir, { recursive: true });
  }
}

function readFiles(dir) {
  if (!fs.existsSync(dir)) return [];
  return fs.readdirSync(dir)
    .filter((f) => f.endsWith('.js'))
    .map((f) => path.join(dir, f));
}

function extractTopBlockComment(source) {
  const match = source.match(/^\s*\/\*\*[\s\S]*?\*\//);
  if (!match) return '';
  const cleaned = match[0]
    .replace(/^\s*\/\*\*/,'')
    .replace(/\*\/$/,'')
    .split('\n')
    .map((l) => l.replace(/^\s*\* ?/, ''))
    .join('\n')
    .trim();
  return cleaned;
}

function extractItems(source) {
  const items = { functions: [], functionVars: [], arrowFunctions: [], classes: [], prototypeMethods: [], exports: [], moduleExports: [] };

  // function declarations
  const fnDeclRe = /^\s*function\s+([A-Za-z_$][\w$]*)\s*\(([^)]*)\)/gm;
  let m;
  while ((m = fnDeclRe.exec(source)) !== null) {
    items.functions.push({ name: m[1], params: m[2].trim() });
  }

  // function expressions assigned to variables
  const fnExprRe = /^\s*(?:var|let|const)\s+([A-Za-z_$][\w$]*)\s*=\s*function\s*\(([^)]*)\)/gm;
  while ((m = fnExprRe.exec(source)) !== null) {
    items.functionVars.push({ name: m[1], params: m[2].trim() });
  }

  // arrow functions with parens
  const arrowParensRe = /^\s*(?:var|let|const)\s+([A-Za-z_$][\w$]*)\s*=\s*\(([^)]*)\)\s*=>/gm;
  while ((m = arrowParensRe.exec(source)) !== null) {
    items.arrowFunctions.push({ name: m[1], params: m[2].trim() });
  }

  // arrow functions single param
  const arrowSingleRe = /^\s*(?:var|let|const)\s+([A-Za-z_$][\w$]*)\s*=\s*([A-Za-z_$][\w$]*)\s*=>/gm;
  while ((m = arrowSingleRe.exec(source)) !== null) {
    items.arrowFunctions.push({ name: m[1], params: m[2].trim() });
  }

  // class declarations
  const classRe = /^\s*class\s+([A-Za-z_$][\w$]*)\b/gm;
  while ((m = classRe.exec(source)) !== null) {
    items.classes.push({ name: m[1] });
  }

  // prototype methods
  const protoRe = /([A-Za-z_$][\w$]*)\.prototype\.([A-Za-z_$][\w$]*)\s*=\s*function\s*\(([^)]*)\)/gm;
  while ((m = protoRe.exec(source)) !== null) {
    items.prototypeMethods.push({ ctor: m[1], name: m[2], params: m[3].trim() });
  }

  // CommonJS exports
  const exportsRe = /\bexports\.([A-Za-z_$][\w$]*)\b/gm;
  while ((m = exportsRe.exec(source)) !== null) {
    items.exports.push(m[1]);
  }
  const moduleExportsRe = /\bmodule\.exports\b/gm;
  if (moduleExportsRe.test(source)) {
    items.moduleExports.push('module.exports');
  }

  // ES module exports (basic)
  const esExportRe = /\bexport\s+(?:default\s+)?(?:function|class|const|let|var)?\s*([A-Za-z_$][\w$]*)?/gm;
  while ((m = esExportRe.exec(source)) !== null) {
    const name = (m[1] || 'default').trim();
    if (name) items.exports.push(name);
  }

  return items;
}

function maybeExamples(source) {
  const lines = source.split('\n');
  const indices = [];
  for (let i = 0; i < lines.length; i++) {
    const l = lines[i].toLowerCase();
    if (l.includes('// usage') || l.includes('//  usage') || l.includes('// example') || l.includes('// examples')) {
      indices.push(i);
    }
  }
  const snippets = [];
  indices.forEach((start) => {
    const end = Math.min(lines.length, start + 20);
    const block = lines.slice(start, end).join('\n');
    snippets.push(block);
  });
  return snippets;
}

function renderDoc(relPath, source, items) {
  const title = `Module: ${relPath}`;
  const top = extractTopBlockComment(source);
  const exampleSnippets = maybeExamples(source);

  let md = '';
  md += `### ${title}\n\n`;
  if (top) {
    md += `${top}\n\n`;
  }

  if (items.classes.length) {
    md += `- **Classes**:\n`;
    items.classes.forEach((c) => {
      md += `  - ${c.name}\n`;
    });
    md += '\n';
  }

  if (items.functions.length || items.functionVars.length || items.arrowFunctions.length || items.prototypeMethods.length) {
    md += `- **Functions**:\n`;

    items.functions.forEach((f) => {
      md += `  - ${f.name}(${f.params})\n`;
      md += `    - **Usage**:\n`;
      md += `      - Call: \`${f.name}(${f.params ? f.params.split(',').map(p=>p.trim() ? '/* '+p.trim()+ ' */' : '').join(', ') : ''})\`\n`;
    });

    items.functionVars.forEach((f) => {
      md += `  - ${f.name}(${f.params})\n`;
      md += `    - **Usage**:\n`;
      md += `      - Call: \`${f.name}(${f.params ? f.params.split(',').map(p=>p.trim() ? '/* '+p.trim()+ ' */' : '').join(', ') : ''})\`\n`;
    });

    items.arrowFunctions.forEach((f) => {
      md += `  - ${f.name}(${f.params})\n`;
      md += `    - **Usage**:\n`;
      md += `      - Call: \`${f.name}(${f.params ? f.params.split(',').map(p=>p.trim() ? '/* '+p.trim()+ ' */' : '').join(', ') : ''})\`\n`;
    });

    items.prototypeMethods.forEach((mth) => {
      md += `  - ${mth.ctor}.prototype.${mth.name}(${mth.params})\n`;
      md += `    - **Usage**:\n`;
      md += `      - Instance: \`const obj = new ${mth.ctor}(/* ...args */)\`\n`;
      md += `      - Call: \`obj.${mth.name}(${mth.params ? mth.params.split(',').map(p=>p.trim() ? '/* '+p.trim()+ ' */' : '').join(', ') : ''})\`\n`;
    });

    md += '\n';
  }

  if (items.exports.length || items.moduleExports.length) {
    md += `- **Module Exports**:\n`;
    items.exports.forEach((e) => {
      md += `  - ${e}\n`;
    });
    items.moduleExports.forEach((e) => {
      md += `  - ${e}\n`;
    });
    md += '\n';
  }

  if (exampleSnippets.length) {
    md += `- **Examples from source (selected)**:\n`;
    exampleSnippets.forEach((snip) => {
      md += `\n\n`; 
      md += '```js\n';
      md += snip.trim() + '\n';
      md += '```\n';
    });
    md += '\n';
  }

  // Add note pointing to original file
  md += `- **Source**: \`${relPath}\``;

  return md.trim() + '\n';
}

function generate() {
  ensureDir(OUT_DIR);
  const files = readFiles(SRC_DIR);

  const indexEntries = [];

  files.forEach((abs) => {
    const rel = path.relative(process.cwd(), abs);
    const base = path.basename(abs, '.js');
    const outPath = path.join(OUT_DIR, `${base}.md`);
    const source = fs.readFileSync(abs, 'utf8');
    const items = extractItems(source);
    const doc = renderDoc(rel, source, items);
    fs.writeFileSync(outPath, doc, 'utf8');
    indexEntries.push({ rel, out: path.relative(DOCS_DIR, outPath) });
  });

  // Write docs/README.md
  let readme = '## API and Components Documentation\n\n';
  readme += 'Below is the index of documented modules and their public functions/classes.\n\n';
  indexEntries.sort((a, b) => a.rel.localeCompare(b.rel));
  indexEntries.forEach((e) => {
    readme += `- **${e.rel}**: [Open](${e.out})\n`;
  });
  readme += '\n';
  fs.writeFileSync(path.join(DOCS_DIR, 'README.md'), readme, 'utf8');
}

if (require.main === module) {
  generate();
  console.log('Documentation generated in ./docs');
}
