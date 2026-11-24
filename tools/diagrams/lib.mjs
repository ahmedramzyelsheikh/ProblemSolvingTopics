export const color = {
  background: '#ffffff',
  border: '#d0d7de',
  text: '#1f2328',
  muted: '#59636e',
  blue: '#0969da',
  green: '#1a7f37',
  red: '#cf222e',
  orange: '#bc4c00',
  purple: '#8250df',
  blueFill: '#ddf4ff',
  greenFill: '#dafbe1',
  redFill: '#ffebe9',
  yellowFill: '#fff8c5',
  purpleFill: '#fbefff',
  grayFill: '#f6f8fa',
};

const sans = "-apple-system, 'Segoe UI', Helvetica, Arial, sans-serif";
const mono = "ui-monospace, SFMono-Regular, 'Cascadia Mono', Consolas, monospace";

export function escape(value) {
  return String(value)
    .replaceAll('&', '&amp;')
    .replaceAll('<', '&lt;')
    .replaceAll('>', '&gt;')
    .replaceAll('"', '&quot;');
}

export function svg(width, height, body, title) {
  return [
    `<svg xmlns="http://www.w3.org/2000/svg" xml:space="preserve" width="${width}" height="${height}" viewBox="0 0 ${width} ${height}" role="img" aria-label="${escape(title)}">`,
    `<title>${escape(title)}</title>`,
    '<defs>',
    `<marker id="arrow" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto-start-reverse"><path d="M0,0 L10,5 L0,10 z" fill="${color.text}"/></marker>`,
    `<marker id="arrow-red" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto-start-reverse"><path d="M0,0 L10,5 L0,10 z" fill="${color.red}"/></marker>`,
    `<marker id="arrow-blue" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto-start-reverse"><path d="M0,0 L10,5 L0,10 z" fill="${color.blue}"/></marker>`,
    '</defs>',
    `<rect x="0" y="0" width="${width}" height="${height}" rx="8" fill="${color.background}" stroke="${color.border}"/>`,
    body,
    '</svg>',
    '',
  ].join('\n');
}

export function text(x, y, value, options = {}) {
  const {
    size = 14,
    weight = 'normal',
    anchor = 'start',
    fill = color.text,
    monospace = false,
    baseline = 'middle',
  } = options;
  return `<text x="${x}" y="${y}" font-family="${monospace ? mono : sans}" font-size="${size}" font-weight="${weight}" text-anchor="${anchor}" dominant-baseline="${baseline}" fill="${fill}">${escape(value)}</text>`;
}

export function rect(x, y, width, height, options = {}) {
  const { fill = color.background, stroke = color.border, strokeWidth = 1, radius = 4, dash } = options;
  const dashAttribute = dash ? ` stroke-dasharray="${dash}"` : '';
  return `<rect x="${x}" y="${y}" width="${width}" height="${height}" rx="${radius}" fill="${fill}" stroke="${stroke}" stroke-width="${strokeWidth}"${dashAttribute}/>`;
}

export function line(x1, y1, x2, y2, options = {}) {
  const { stroke = color.text, strokeWidth = 1.5, arrow = null, dash } = options;
  const marker = arrow ? ` marker-end="url(#${arrow})"` : '';
  const dashAttribute = dash ? ` stroke-dasharray="${dash}"` : '';
  return `<line x1="${x1}" y1="${y1}" x2="${x2}" y2="${y2}" stroke="${stroke}" stroke-width="${strokeWidth}"${dashAttribute}${marker}/>`;
}

export function path(d, options = {}) {
  const { stroke = color.text, strokeWidth = 1.5, fill = 'none', arrow = null, dash } = options;
  const marker = arrow ? ` marker-end="url(#${arrow})"` : '';
  const dashAttribute = dash ? ` stroke-dasharray="${dash}"` : '';
  return `<path d="${d}" fill="${fill}" stroke="${stroke}" stroke-width="${strokeWidth}"${dashAttribute}${marker}/>`;
}

export function circle(cx, cy, r, options = {}) {
  const { fill = color.background, stroke = color.border, strokeWidth = 1 } = options;
  return `<circle cx="${cx}" cy="${cy}" r="${r}" fill="${fill}" stroke="${stroke}" stroke-width="${strokeWidth}"/>`;
}

export function cells(x, y, values, options = {}) {
  const { width = 44, height = 36, fills = {}, strokes = {}, bold = new Set(), size = 15 } = options;
  const parts = [];
  values.forEach((value, i) => {
    const cx = x + i * width;
    const stroke = strokes[i] ?? color.border;
    parts.push(rect(cx, y, width, height, {
      fill: fills[i] ?? color.background,
      stroke,
      strokeWidth: strokes[i] ? 2.5 : 1,
      radius: 0,
    }));
    parts.push(text(cx + width / 2, y + height / 2 + 1, value, {
      anchor: 'middle',
      monospace: true,
      size,
      weight: bold.has(i) ? 'bold' : 'normal',
    }));
  });
  return parts.join('\n');
}

export function legend(x, y, items) {
  const parts = [];
  let cx = x;
  for (const item of items) {
    parts.push(rect(cx, y - 8, 16, 16, { fill: item.fill, stroke: item.stroke ?? color.border, strokeWidth: item.stroke ? 2 : 1, radius: 3 }));
    parts.push(text(cx + 22, y, item.label, { size: 12, fill: color.muted }));
    cx += 34 + item.label.length * 6.6;
  }
  return parts.join('\n');
}

export function arrayTrace(spec) {
  const {
    title,
    subtitle,
    values,
    steps,
    cellWidth = 44,
    cellHeight = 36,
    captionWidth = 120,
    noteWidth = 330,
    legendItems = [],
    indexLabels = null,
    noteGap = 24,
  } = spec;
  const left = 24;
  const top = subtitle ? 78 : 58;
  const rowGap = 14;
  const arrayX = left + captionWidth;
  const arrayWidth = values.length * cellWidth;
  const width = arrayX + arrayWidth + noteGap + noteWidth;
  const rowHeight = cellHeight + rowGap;
  const legendHeight = legendItems.length ? 36 : 0;
  const height = top + 26 + steps.length * rowHeight + legendHeight + 8;
  const parts = [text(left, 28, title, { size: 18, weight: 'bold' })];
  if (subtitle) parts.push(text(left, 52, subtitle, { size: 13, fill: color.muted }));
  values.forEach((_, i) => {
    parts.push(text(arrayX + i * cellWidth + cellWidth / 2, top + 6, String(indexLabels ? indexLabels[i] : i), { anchor: 'middle', size: 11, fill: color.muted, monospace: true }));
  });
  steps.forEach((step, row) => {
    const y = top + 20 + row * rowHeight;
    parts.push(text(left, y + cellHeight / 2, step.caption, { size: 13, weight: 'bold', fill: step.captionColor ?? color.text }));
    parts.push(cells(arrayX, y, step.values ?? values, {
      width: cellWidth,
      height: cellHeight,
      fills: step.fills ?? {},
      strokes: step.strokes ?? {},
      bold: new Set(step.bold ?? []),
    }));
    const grouped = new Map();
    for (const marker of step.markers ?? []) {
      const group = grouped.get(marker.index) ?? [];
      group.push(marker);
      grouped.set(marker.index, group);
    }
    for (const [index, group] of grouped) {
      parts.push(text(arrayX + index * cellWidth + cellWidth / 2, y + cellHeight + 7, group.map((m) => m.label).join(','), {
        anchor: 'middle', size: 11, weight: 'bold', fill: group[0].color ?? color.blue,
      }));
    }
    const notes = Array.isArray(step.note) ? step.note : [step.note ?? ''];
    notes.forEach((note, k) => {
      const offset = (k - (notes.length - 1) / 2) * 16;
      parts.push(text(arrayX + arrayWidth + noteGap, y + cellHeight / 2 + offset, note, { size: 13, monospace: true, fill: step.noteColor ?? color.text }));
    });
  });
  if (legendItems.length) parts.push(legend(left, height - 26, legendItems));
  return svg(width, height, parts.join('\n'), title);
}

export function table(spec) {
  const { title, subtitle, columns, rows, rowFills = {}, columnWidths } = spec;
  const left = 24;
  const top = subtitle ? 74 : 54;
  const rowHeight = 34;
  const widths = columnWidths ?? columns.map(() => 140);
  const width = left * 2 + widths.reduce((a, b) => a + b, 0);
  const height = top + rowHeight * (rows.length + 1) + 24;
  const parts = [text(left, 28, title, { size: 18, weight: 'bold' })];
  if (subtitle) parts.push(text(left, 52, subtitle, { size: 13, fill: color.muted }));
  const drawRow = (values, y, fill, header) => {
    let x = left;
    values.forEach((value, i) => {
      parts.push(rect(x, y, widths[i], rowHeight, { fill, radius: 0 }));
      parts.push(text(x + 10, y + rowHeight / 2 + 1, value, {
        size: 13, monospace: !header, weight: header ? 'bold' : 'normal',
      }));
      x += widths[i];
    });
  };
  drawRow(columns, top, color.grayFill, true);
  rows.forEach((values, r) => drawRow(values, top + rowHeight * (r + 1), rowFills[r] ?? color.background, false));
  return svg(width, height, parts.join('\n'), title);
}

export function lineChart(spec) {
  const { title, subtitle, series, xMin = 1, xMax, yMax, xLabel, yLabel, width = 760, height = 440 } = spec;
  const plot = { left: 70, top: subtitle ? 80 : 60, right: width - 200, bottom: height - 60 };
  const sx = (x) => plot.left + ((x - xMin) / (xMax - xMin)) * (plot.right - plot.left);
  const sy = (y) => plot.bottom - (Math.min(y, yMax) / yMax) * (plot.bottom - plot.top);
  const parts = [text(24, 28, title, { size: 18, weight: 'bold' })];
  if (subtitle) parts.push(text(24, 52, subtitle, { size: 13, fill: color.muted }));
  const ticks = 5;
  for (let i = 0; i <= ticks; i++) {
    const yValue = (yMax / ticks) * i;
    const y = sy(yValue);
    parts.push(line(plot.left, y, plot.right, y, { stroke: color.border, strokeWidth: 1, dash: i === 0 ? undefined : '3 4' }));
    parts.push(text(plot.left - 8, y, String(Math.round(yValue)), { anchor: 'end', size: 11, fill: color.muted }));
    const xValue = xMin + ((xMax - xMin) / ticks) * i;
    parts.push(text(sx(xValue), plot.bottom + 16, String(Math.round(xValue)), { anchor: 'middle', size: 11, fill: color.muted }));
  }
  parts.push(line(plot.left, plot.top, plot.left, plot.bottom, { stroke: color.muted }));
  parts.push(line(plot.left, plot.bottom, plot.right, plot.bottom, { stroke: color.muted }));
  parts.push(text((plot.left + plot.right) / 2, height - 18, xLabel, { anchor: 'middle', size: 13, fill: color.muted }));
  parts.push(`<text x="20" y="${(plot.top + plot.bottom) / 2}" transform="rotate(-90 20 ${(plot.top + plot.bottom) / 2})" font-family="${sans}" font-size="13" text-anchor="middle" fill="${color.muted}">${escape(yLabel)}</text>`);
  series.forEach((s, k) => {
    const points = [];
    const samples = 240;
    for (let i = 0; i <= samples; i++) {
      const x = xMin + ((xMax - xMin) * i) / samples;
      const y = s.fn(x);
      points.push(`${sx(x).toFixed(1)},${sy(y).toFixed(1)}`);
      if (y > yMax) break;
    }
    parts.push(`<polyline points="${points.join(' ')}" fill="none" stroke="${s.color}" stroke-width="2.5"/>`);
    const ly = plot.top + 10 + k * 26;
    parts.push(line(plot.right + 24, ly, plot.right + 52, ly, { stroke: s.color, strokeWidth: 3 }));
    parts.push(text(plot.right + 60, ly, s.name, { size: 13, monospace: true }));
  });
  return svg(width, height, parts.join('\n'), title);
}
