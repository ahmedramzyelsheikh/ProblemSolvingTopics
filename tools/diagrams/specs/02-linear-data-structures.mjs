import { arrayTrace, circle, color, line, path, rect, svg, table, text } from '../lib.mjs';

const base = 'topics/02-linear-data-structures';

function growthTrace() {
  const slots = 16;
  let capacity = 0;
  const data = [];
  let moves = 0;
  const steps = [];
  for (let value = 1; value <= 9; value++) {
    let note = `push ${value}`;
    let resized = false;
    if (data.length === capacity) {
      const next = capacity === 0 ? 1 : capacity * 2;
      note = `full: allocate ${next}, copy ${data.length}, push ${value}`;
      moves += data.length;
      capacity = next;
      resized = true;
    }
    data.push(value);
    const values = Array.from({ length: slots }, (_, i) => (i < data.length ? String(data[i]) : ''));
    const fills = {};
    for (let i = 0; i < slots; i++) {
      if (i < data.length - 1) fills[i] = resized ? color.yellowFill : color.blueFill;
      else if (i === data.length - 1) fills[i] = color.greenFill;
      else if (i < capacity) fills[i] = color.background;
      else fills[i] = color.grayFill;
    }
    steps.push({ caption: `size ${data.length}, cap ${capacity}`, values, fills, note: [note, `copies so far: ${moves}`], noteColor: resized ? color.orange : color.text });
  }
  return arrayTrace({
    title: 'Dynamic array: capacity doubles when it is full',
    subtitle: 'yellow = elements copied during a resize, green = the new element, grey = not allocated',
    values: Array(slots).fill(''),
    steps,
    cellWidth: 34,
    captionWidth: 130,
    noteWidth: 330,
  });
}

function amortizedTable() {
  const rows = [];
  let capacity = 0;
  let copies = 0;
  for (let n = 1; n <= 17; n++) {
    let copied = 0;
    if (n - 1 === capacity) {
      copied = n - 1;
      capacity = capacity === 0 ? 1 : capacity * 2;
    }
    copies += copied;
    if ([1, 2, 3, 5, 9, 16, 17].includes(n)) {
      rows.push([String(n), String(capacity), String(copied), String(copies), (copies / n).toFixed(2)]);
    }
  }
  return table({
    title: 'Amortised cost of push_back with doubling',
    subtitle: 'copies happen at sizes 1, 2, 4, 8, 16, …: their total is below 2n, so each push costs O(1) on average',
    columns: ['push #', 'capacity', 'copies now', 'copies total', 'total / n'],
    columnWidths: [90, 100, 120, 130, 110],
    rows,
    rowFills: { 4: color.yellowFill, 6: color.yellowFill },
  });
}

function nextGreaterTrace() {
  const a = [2, 1, 2, 4, 3];
  const result = Array(a.length).fill(-1);
  const stack = [];
  const steps = [];
  for (let i = 0; i < a.length; i++) {
    const popped = [];
    while (stack.length && a[stack[stack.length - 1]] < a[i]) {
      const j = stack.pop();
      result[j] = i;
      popped.push(j);
    }
    stack.push(i);
    const strokes = {};
    for (const s of stack) strokes[s] = color.purple;
    const fills = {};
    for (const j of popped) fills[j] = color.greenFill;
    steps.push({
      caption: `i = ${i} (${a[i]})`,
      fills,
      strokes,
      bold: [i],
      note: [`${popped.length ? `pop ${popped.map((j) => `${a[j]}@${j}`).join(', ')} → answer ${i}` : 'nothing smaller on the stack'}`, `stack (indices) = [${stack.join(', ')}]`],
    });
  }
  steps.push({ caption: 'result', values: result.map(String), note: 'indices left on the stack keep −1', noteColor: color.green });
  return arrayTrace({
    title: 'Next greater element with a monotonic stack',
    subtitle: 'the stack holds indices whose answer is still unknown; their values are non-increasing',
    values: a.map(String),
    steps,
    captionWidth: 100,
    noteWidth: 360,
    legendItems: [
      { label: 'on the stack', fill: color.background, stroke: color.purple },
      { label: 'answered now', fill: color.greenFill },
    ],
  });
}

function histogram() {
  const h = [2, 1, 5, 6, 2, 3];
  let best = { area: 0, left: 0, right: 0, height: 0 };
  for (let l = 0; l < h.length; l++) {
    let low = Infinity;
    for (let r = l; r < h.length; r++) {
      low = Math.min(low, h[r]);
      if (low * (r - l + 1) > best.area) best = { area: low * (r - l + 1), left: l, right: r, height: low };
    }
  }
  const width = 760;
  const height = 330;
  const unit = 36;
  const barWidth = 60;
  const x0 = 60;
  const y0 = 280;
  const parts = [
    text(24, 28, 'Largest rectangle in a histogram', { size: 18, weight: 'bold' }),
    text(24, 52, 'when a bar is popped, the stack tells how far it extends left; the current index tells how far right', { size: 13, fill: color.muted }),
  ];
  h.forEach((value, i) => {
    parts.push(rect(x0 + i * barWidth, y0 - value * unit / 1.5, barWidth - 4, value * unit / 1.5, { fill: color.blueFill, stroke: color.blue, radius: 0 }));
    parts.push(text(x0 + i * barWidth + barWidth / 2 - 2, y0 + 14, String(value), { anchor: 'middle', size: 13, monospace: true }));
  });
  parts.push(rect(x0 + best.left * barWidth, y0 - best.height * unit / 1.5, (best.right - best.left + 1) * barWidth - 4, best.height * unit / 1.5, {
    fill: 'none', stroke: color.green, strokeWidth: 3, radius: 0,
  }));
  parts.push(line(x0 - 10, y0, x0 + h.length * barWidth + 10, y0, { stroke: color.text }));
  const tx = x0 + h.length * barWidth + 40;
  const notes = [
    'pop 6 at i = 4: width 1 → 6',
    'pop 5 at i = 4: width 2 → 10 (best)',
    'pop 3 at i = 6: width 1 → 3',
    'pop 2 at i = 6: width 4 → 8',
    'pop 1 at i = 6: width 6 → 6',
  ];
  notes.forEach((n, k) => parts.push(text(tx, 110 + k * 28, n, { size: 13, monospace: true, fill: k === 1 ? color.green : color.text, weight: k === 1 ? 'bold' : 'normal' })));
  parts.push(text(tx, 110 + 5 * 28 + 10, `answer: height ${best.height} × width ${best.right - best.left + 1} = ${best.area}`, { size: 14, weight: 'bold', fill: color.green }));
  return svg(width, height, parts.join('\n'), 'Largest rectangle in a histogram');
}

function ringBufferTrace() {
  const capacity = 8;
  const data = Array(capacity).fill('');
  let head = 0;
  let size = 0;
  const steps = [];
  const ops = [['push_back', 'a'], ['push_back', 'b'], ['push_back', 'c'], ['pop_front'], ['pop_front'], ['push_back', 'd'], ['push_back', 'e'], ['push_back', 'f'], ['push_back', 'g'], ['push_back', 'h'], ['push_back', 'i'], ['push_front', 'z'], ['pop_back']];
  for (const [op, value] of ops) {
    let note;
    if (op === 'push_back') {
      data[(head + size) % capacity] = value;
      size++;
      note = `push_back ${value} at (head + size − 1) mod 8`;
    } else if (op === 'push_front') {
      head = (head + capacity - 1) % capacity;
      data[head] = value;
      size++;
      note = `push_front ${value}: head = (head − 1) mod 8`;
    } else if (op === 'pop_front') {
      note = `pop_front ${data[head]}`;
      data[head] = '';
      head = (head + 1) % capacity;
      size--;
    } else {
      size--;
      const index = (head + size) % capacity;
      note = `pop_back ${data[index]}`;
      data[index] = '';
    }
    const fills = {};
    for (let k = 0; k < size; k++) fills[(head + k) % capacity] = color.blueFill;
    const markers = [{ index: head, label: 'head', color: color.green }];
    const tail = (head + size) % capacity;
    if (size < capacity) markers.push({ index: tail, label: 'tail', color: color.orange });
    steps.push({ caption: op, values: [...data], fills, markers, note: [note, `head = ${head}, size = ${size}`] });
  }
  return arrayTrace({
    title: 'Ring buffer deque (capacity 8)',
    subtitle: 'indices wrap around modulo the capacity; nothing is ever shifted',
    values: data,
    steps,
    cellWidth: 40,
    captionWidth: 100,
    noteWidth: 330,
  });
}

function twoStacksTable() {
  const inStack = [];
  const outStack = [];
  const rows = [];
  const ops = [['push', 1], ['push', 2], ['push', 3], ['pop'], ['push', 4], ['pop'], ['pop'], ['pop']];
  for (const [op, value] of ops) {
    let note = '';
    if (op === 'push') {
      inStack.push(value);
      note = `push ${value} onto in`;
    } else {
      if (!outStack.length) {
        const moved = inStack.length;
        while (inStack.length) outStack.push(inStack.pop());
        note = `out empty: move ${moved} → `;
      }
      note += `pop ${outStack.pop()} from out`;
    }
    rows.push([op === 'push' ? `push ${value}` : 'pop', `[${inStack.join(', ')}]`, `[${outStack.join(', ')}]`, note]);
  }
  return table({
    title: 'A queue from two stacks',
    subtitle: 'each element is moved from in to out at most once, so every operation is O(1) amortised',
    columns: ['operation', 'in (top →)', 'out (top →)', 'what happens'],
    columnWidths: [110, 130, 130, 330],
    rows,
    rowFills: { 3: color.yellowFill },
  });
}

function listNodes(parts, values, nextOf, y, x0, highlight = {}) {
  const w = 54;
  const gap = 40;
  values.forEach((v, i) => {
    const x = x0 + i * (w + gap);
    parts.push(rect(x, y, w, 32, { fill: highlight[i] ?? color.background, stroke: color.border, radius: 6 }));
    parts.push(text(x + w / 2, y + 17, String(v), { anchor: 'middle', monospace: true, size: 14 }));
  });
  values.forEach((_, i) => {
    const target = nextOf(i);
    const x = x0 + i * (w + gap);
    if (target === null) {
      parts.push(text(x + w / 2, y + 48, 'null', { anchor: 'middle', size: 11, fill: color.muted, monospace: true }));
      return;
    }
    const tx = x0 + target * (w + gap);
    if (target > i) parts.push(line(x + w, y + 12, tx - 2, y + 12, { arrow: 'arrow-blue', stroke: color.blue }));
    else parts.push(line(x, y + 22, tx + w + 2, y + 22, { arrow: 'arrow-red', stroke: color.red }));
  });
}

function reverseList() {
  const values = [1, 2, 3, 4];
  const width = 780;
  const height = 420;
  const parts = [
    text(24, 28, 'Reversing a singly linked list in place', { size: 18, weight: 'bold' }),
    text(24, 52, 'three pointers: prev, cur, next; each step flips one arrow (red) and moves forward', { size: 13, fill: color.muted }),
  ];
  for (let step = 0; step <= 4; step++) {
    const y = 80 + step * 66;
    const nextOf = (i) => (i < step ? (i === 0 ? null : i - 1) : i + 1 < values.length ? i + 1 : null);
    const highlight = {};
    if (step > 0) highlight[step - 1] = color.greenFill;
    if (step < values.length) highlight[step] = color.yellowFill;
    listNodes(parts, values, nextOf, y, 140, highlight);
    parts.push(text(24, y + 17, step === 0 ? 'start' : step === 4 ? 'done' : `step ${step}`, { size: 13, weight: 'bold' }));
    const desc = step === 0 ? 'prev = null, cur = 1' : step === 4 ? 'cur = null → return prev (4)' : `prev = ${step}, cur = ${step + 1}`;
    parts.push(text(530, y + 17, desc, { size: 12, monospace: true, fill: step === 4 ? color.green : color.text }));
  }
  return svg(width, height, parts.join('\n'), 'Reversing a linked list');
}

function floydTable() {
  const tailLength = 3;
  const cycleLength = 5;
  const next = (i) => (i + 1 < tailLength + cycleLength ? i + 1 : tailLength);
  let slow = 0;
  let fast = 0;
  const rows = [];
  let step = 0;
  do {
    slow = next(slow);
    fast = next(next(fast));
    step++;
    rows.push([String(step), String(slow), String(fast), slow === fast ? 'meet' : '']);
  } while (slow !== fast);
  let a = 0;
  let b = slow;
  let phase2 = 0;
  while (a !== b) {
    a = next(a);
    b = next(b);
    phase2++;
    rows.push([`2.${phase2}`, String(a), String(b), a === b ? `cycle starts at node ${a}` : '']);
  }
  const rowFills = {};
  rows.forEach((r, k) => {
    if (r[3]) rowFills[k] = color.greenFill;
  });
  return table({
    title: "Floyd's tortoise and hare: tail of 3 nodes, cycle of 5 (nodes 3 … 7)",
    subtitle: 'phase 1: slow +1, fast +2 until they meet; phase 2: one pointer restarts at the head, both move +1',
    columns: ['step', 'slow', 'fast / second pointer', 'event'],
    columnWidths: [80, 80, 200, 260],
    rows,
    rowFills,
  });
}

function splitmix(x) {
  const mask = (1n << 64n) - 1n;
  let z = (BigInt.asUintN(64, x) + 0x9E3779B97F4A7C15n) & mask;
  z = ((z ^ (z >> 30n)) * 0xBF58476D1CE4E5B9n) & mask;
  z = ((z ^ (z >> 27n)) * 0x94D049BB133111EBn) & mask;
  return z ^ (z >> 31n);
}

function probeTrace() {
  const capacity = 8;
  const keys = [17, 25, 4, 33, 12];
  const slots = Array(capacity).fill('');
  const steps = [];
  for (const key of keys) {
    const home = key % capacity;
    let index = home;
    let probes = 1;
    while (slots[index] !== '') {
      index = (index + 1) % capacity;
      probes++;
    }
    slots[index] = String(key);
    const fills = {};
    for (let k = 0, i = home; k < probes; k++, i = (i + 1) % capacity) fills[i] = k === probes - 1 ? color.greenFill : color.redFill;
    steps.push({
      caption: `insert ${key}`,
      values: [...slots],
      fills,
      markers: [{ index: home, label: 'home', color: color.blue }],
      note: `${key} mod 8 = ${home}${probes > 1 ? `, ${probes - 1} collision${probes > 2 ? 's' : ''} → slot ${index}` : ' → free'}`,
      noteColor: probes > 1 ? color.orange : color.text,
    });
  }
  return arrayTrace({
    title: 'Open addressing with linear probing',
    subtitle: 'h(k) = k mod 8; on a collision try the next slot; red = occupied slots that were probed',
    values: slots,
    steps,
    cellWidth: 44,
    captionWidth: 100,
    noteWidth: 300,
  });
}

function antiHashTable() {
  const measure = (keys, capacity, hash) => {
    const used = new Set();
    let maxProbe = 0;
    let total = 0;
    for (const key of keys) {
      let index = Number(hash(BigInt(key)) & BigInt(capacity - 1));
      let probes = 1;
      while (used.has(index)) {
        index = (index + 1) % capacity;
        probes++;
      }
      used.add(index);
      maxProbe = Math.max(maxProbe, probes);
      total += probes;
    }
    return [maxProbe, (total / keys.length).toFixed(1)];
  };
  const identity = (x) => x;
  const rows = [];
  const capacity = 1 << 13;
  for (const [label, keys] of [
    ['0, 1, 2, …', Array.from({ length: 2000 }, (_, i) => i)],
    ['random', Array.from({ length: 2000 }, (_, i) => (i * 7919 * 104729) % 1000003)],
    ['multiples of 2²⁰', Array.from({ length: 2000 }, (_, i) => i * 2 ** 20)],
  ]) {
    const [im, ia] = measure(keys, capacity, identity);
    const [sm, sa] = measure(keys, capacity, splitmix);
    rows.push([label, `${im} / ${ia}`, `${sm} / ${sa}`]);
  }
  return table({
    title: 'Anti-hash input: 2000 keys in a table of 8192 slots',
    subtitle: 'max probes / average probes; an identity hash keeps only the low bits, which are all zero for multiples of 2²⁰',
    columns: ['keys', 'identity hash', 'splitmix64'],
    columnWidths: [200, 220, 220],
    rows,
    rowFills: { 2: color.redFill },
  });
}

function heapTree() {
  const a = [1, 3, 2, 7, 4, 5, 9, 8, 10];
  const width = 820;
  const height = 360;
  const parts = [
    text(24, 28, 'A binary min-heap is a complete tree stored in an array', { size: 18, weight: 'bold' }),
    text(24, 52, 'children of i are 2i + 1 and 2i + 2, parent is (i − 1) / 2; every parent ≤ its children', { size: 13, fill: color.muted }),
  ];
  const pos = (i) => {
    const level = Math.floor(Math.log2(i + 1));
    const first = 2 ** level - 1;
    const count = 2 ** level;
    const span = 520;
    const x = 40 + ((i - first) + 0.5) * (span / count);
    return [x, 90 + level * 62];
  };
  a.forEach((_, i) => {
    for (const child of [2 * i + 1, 2 * i + 2]) {
      if (child < a.length) {
        const [x1, y1] = pos(i);
        const [x2, y2] = pos(child);
        parts.push(line(x1, y1 + 16, x2, y2 - 16, { stroke: color.muted }));
      }
    }
  });
  a.forEach((v, i) => {
    const [x, y] = pos(i);
    parts.push(circle(x, y, 17, { fill: i === 0 ? color.greenFill : color.blueFill, stroke: i === 0 ? color.green : color.blue, strokeWidth: 1.5 }));
    parts.push(text(x, y + 1, String(v), { anchor: 'middle', monospace: true, size: 13 }));
    parts.push(text(x + 20, y - 14, String(i), { size: 10, fill: color.muted, monospace: true }));
  });
  const ax = 600;
  parts.push(text(ax, 92, 'array layout', { size: 13, weight: 'bold' }));
  a.forEach((v, i) => {
    parts.push(rect(ax + (i % 5) * 40, 110 + Math.floor(i / 5) * 60, 40, 32, { fill: i === 0 ? color.greenFill : color.blueFill, radius: 0 }));
    parts.push(text(ax + (i % 5) * 40 + 20, 127 + Math.floor(i / 5) * 60, String(v), { anchor: 'middle', monospace: true }));
    parts.push(text(ax + (i % 5) * 40 + 20, 152 + Math.floor(i / 5) * 60, String(i), { anchor: 'middle', size: 10, fill: color.muted, monospace: true }));
  });
  parts.push(text(ax, 260, 'top = a[0] (the minimum)', { size: 12, monospace: true, fill: color.green }));
  parts.push(text(ax, 282, 'height = ⌊log₂ n⌋ → push / pop', { size: 12, monospace: true }));
  parts.push(text(ax, 300, 'cost O(log n)', { size: 12, monospace: true }));
  return svg(width, height, parts.join('\n'), 'Binary heap layout');
}

function siftUpTrace() {
  const a = [1, 3, 2, 7, 4, 5, 9, 8, 10];
  const steps = [{ caption: 'start', values: a.map(String), note: 'valid min-heap' }];
  a.push(0);
  let i = a.length - 1;
  steps.push({ caption: 'push 0', values: a.map(String), fills: { [i]: color.yellowFill }, note: 'append at the end (index 9)' });
  while (i > 0) {
    const parent = Math.floor((i - 1) / 2);
    if (a[i] >= a[parent]) break;
    [a[i], a[parent]] = [a[parent], a[i]];
    steps.push({
      caption: `swap ${i} ↔ ${parent}`,
      values: a.map(String),
      fills: { [parent]: color.yellowFill, [i]: color.blueFill },
      note: `0 < parent ${a[i]} → move up to index ${parent}`,
    });
    i = parent;
  }
  steps.push({ caption: 'done', values: a.map(String), fills: { 0: color.greenFill }, note: 'reached the root: heap order restored', noteColor: color.green });
  return arrayTrace({
    title: 'Sift-up after push',
    subtitle: 'the new value climbs while it is smaller than its parent: at most log₂ n swaps',
    values: a.map(String),
    steps,
    cellWidth: 42,
    captionWidth: 110,
    noteWidth: 310,
  });
}

export default {
  [`${base}/01-dynamic-arrays/images/growth.svg`]: growthTrace(),
  [`${base}/01-dynamic-arrays/images/amortized-cost.svg`]: amortizedTable(),
  [`${base}/02-stacks-and-monotonic-stack/images/next-greater.svg`]: nextGreaterTrace(),
  [`${base}/02-stacks-and-monotonic-stack/images/histogram.svg`]: histogram(),
  [`${base}/03-queues-and-deques/images/ring-buffer.svg`]: ringBufferTrace(),
  [`${base}/03-queues-and-deques/images/two-stacks.svg`]: twoStacksTable(),
  [`${base}/04-linked-lists/images/reverse.svg`]: reverseList(),
  [`${base}/04-linked-lists/images/floyd.svg`]: floydTable(),
  [`${base}/05-hashing-and-hash-tables/images/linear-probing.svg`]: probeTrace(),
  [`${base}/05-hashing-and-hash-tables/images/anti-hash.svg`]: antiHashTable(),
  [`${base}/06-heaps-and-priority-queues/images/heap-layout.svg`]: heapTree(),
  [`${base}/06-heaps-and-priority-queues/images/sift-up.svg`]: siftUpTrace(),
};
