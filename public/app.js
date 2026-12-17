/* =========================================================
   DSA Visual Lab — Frontend (talks to the C++ backend)

   The C++ server does all the data-structure work and replies
   with JSON "steps". This file only:
     1. sends requests to the C++ server   ->  api()
     2. draws the data structures          ->  TreeView, render functions
     3. plays the steps one by one         ->  await wait()

   Sections:
     1. Helpers (timing, API, logging, canvas)
     2. Navigation
     3. C++ code snippets shown in the panels
     4. TreeView: draws any tree on a canvas
     5. Tree Basics page
     6. BST & AVL page
     7. Stack & Queue page
     8. Linked List page
   ========================================================= */
'use strict';

/* ================= 1. HELPERS ================= */
const $  = (s, r = document) => r.querySelector(s);
const $$ = (s, r = document) => [...r.querySelectorAll(s)];

let busy = false;       // true while an animation is playing
let stopFlag = false;   // set by the Stop button
const speedEl = $('#speed');
speedEl.addEventListener('input', () => ($('#speedLabel').textContent = speedEl.value));

const delay = () => 1300 - speedEl.value * 120;          // speed 1 -> 1180ms, 10 -> 100ms
const sleep = ms => new Promise(res => setTimeout(res, ms));

// Pause between steps. If Stop was pressed it throws, which ends the animation.
async function wait(mult = 1) {
  await sleep(delay() * mult);
  if (stopFlag) throw new Error('STOP');
}

// Run one operation at a time
async function run(fn) {
  if (busy) { toast('Please wait for the current animation (or press Stop)'); return; }
  busy = true; stopFlag = false; document.body.classList.add('busy');
  try { await fn(); }
  catch (e) {
    if (e.message === 'STOP') toast('Animation stopped');
    else if (e.message !== 'HANDLED') { console.error(e); toast('Error: ' + e.message); }
  } finally {
    busy = false; stopFlag = false; document.body.classList.remove('busy');
  }
}
$('#stopBtn').addEventListener('click', () => { if (busy) stopFlag = true; });

let toastTimer;
function toast(msg) {
  const t = $('#toast');
  t.innerHTML = msg; t.classList.add('show');
  clearTimeout(toastTimer);
  toastTimer = setTimeout(() => t.classList.remove('show'), 2500);
}

// ---- Talking to the C++ backend ----
function setBackend(on) {
  const pill = $('#backendPill');
  pill.textContent = on ? '● C++ backend connected' : '● C++ backend offline';
  pill.className = 'backend-pill ' + (on ? 'on' : 'off');
  $('#backendBanner').classList.toggle('show', !on);
}
async function api(path) {
  let res;
  try { res = await fetch(path); }
  catch (e) { setBackend(false); toast('Cannot reach the C++ backend'); throw new Error('HANDLED'); }
  if (!res.ok) { setBackend(false); toast('Backend error ' + res.status); throw new Error('HANDLED'); }
  const data = await res.json();
  setBackend(true);
  if (!data.ok) { toast(data.error || 'Error'); throw new Error('HANDLED'); }
  return data;
}

// Step log: newest message on top
function makeLogger(selector) {
  const el = $(selector);
  return {
    add(html, type = '') {
      if (!html) return;
      const li = document.createElement('li');
      li.className = type; li.innerHTML = html.replace(/->/g, '→');
      el.prepend(li);
      while (el.children.length > 80) el.lastChild.remove();
    },
    clear() { el.innerHTML = ''; }
  };
}

// Sharp canvas on high-DPI screens
function fitCanvas(canvas, height) {
  const dpr = window.devicePixelRatio || 1;
  const w = canvas.parentElement.clientWidth;
  canvas.style.width = w + 'px';
  canvas.style.height = height + 'px';
  canvas.width = w * dpr;
  canvas.height = height * dpr;
  const ctx = canvas.getContext('2d');
  ctx.setTransform(dpr, 0, 0, dpr, 0, 0);
  return { ctx, w, h: height };
}
function circle(ctx, x, y, r, fill, stroke = 'rgba(255,255,255,.35)', lw = 2) {
  ctx.beginPath(); ctx.arc(x, y, r, 0, Math.PI * 2);
  ctx.fillStyle = fill; ctx.fill();
  ctx.lineWidth = lw; ctx.strokeStyle = stroke; ctx.stroke();
}
function text(ctx, str, x, y, size = 14, color = '#0a0a0a', weight = 'bold') {
  ctx.font = `${weight} ${size}px "Segoe UI", system-ui, sans-serif`;
  ctx.fillStyle = color; ctx.textAlign = 'center'; ctx.textBaseline = 'middle';
  ctx.fillText(str, x, y);
}
const randInt = (a, b) => a + Math.floor(Math.random() * (b - a + 1));

/* ================= 2. NAVIGATION ================= */
const views = {};   // each page registers { onShow, onResize }
function showView(name) {
  if (busy) stopFlag = true;
  $$('.view').forEach(v => v.classList.toggle('active', v.id === name));
  $$('.nav-btn').forEach(b => b.classList.toggle('active', b.dataset.view === name));
  if (views[name] && views[name].onShow) views[name].onShow();
  window.scrollTo({ top: 0 });
}
$$('[data-view]').forEach(b => b.addEventListener('click', () => showView(b.dataset.view)));
window.addEventListener('resize', () => {
  const active = $('.view.active');
  if (active && views[active.id] && views[active.id].onResize) views[active.id].onResize();
});

/* ================= 3. C++ CODE SNIPPETS ================= */
const CODE = {
  insert:
`// tree.h  —  insertTree(value)
treeNode* temp = root;
treeNode* parent = NULL;
while (temp != NULL) {          // 1. walk down
    parent = temp;
    if (value < temp->value)
        temp = temp->left;      //    smaller: go left
    else
        temp = temp->right;     //    bigger: go right
}
treeNode* newNode = createTreeNode(value);
if (value < parent->value)      // 2. attach
    parent->left = newNode;
else
    parent->right = newNode;

balanceTree(true);              // 3. AVL only`,
  rotate:
`// tree.h  —  rotations
treeNode* rotateRight(treeNode* y) {
    treeNode* x = y->left;
    y->left = x->right;
    x->right = y;
    return x;               // x is the new top
}

// balanceTree(): z = unbalanced node
if (bf > 1) {                          // left too tall
    if (balanceFactor(z->left) < 0)    // LR case
        z->left = rotateLeft(z->left);
    else                               // LL case
        replaceChild(parent, z, rotateRight(z));
}`,
  delete:
`// tree.h  —  deleteTree(value)
// CASE 1: leaf
if (temp->left == NULL && temp->right == NULL) {
    replaceChild(parent, temp, NULL);
    delete temp;
}
// CASE 2: one child
else if (temp->left == NULL || temp->right == NULL) {
    replaceChild(parent, temp, child);
    delete temp;
}
// CASE 3: two children
else {
    treeNode* succ = temp->right;      // go right once
    while (succ->left != NULL)         // then left
        succ = succ->left;
    temp->value = succ->value;         // copy it up
    // ...then delete the old successor
}`,
  search:
`// tree.h  —  searchTree(value)
treeNode* temp = root;
while (temp != NULL) {
    if (value == temp->value)
        return;                  // found
    if (value < temp->value)
        temp = temp->left;       // go left
    else
        temp = temp->right;      // go right
}
// temp == NULL: not found`,
  inorder:
`// Left -> Root -> Right  (sorted for a BST)
void inorder(treeNode* n) {
    if (n == NULL) return;
    inorder(n->left);
    visitNode(n);
    inorder(n->right);
}`,
  preorder:
`// Root -> Left -> Right
void preorder(treeNode* n) {
    if (n == NULL) return;
    visitNode(n);
    preorder(n->left);
    preorder(n->right);
}`,
  postorder:
`// Left -> Right -> Root
void postorder(treeNode* n) {
    if (n == NULL) return;
    postorder(n->left);
    postorder(n->right);
    visitNode(n);
}`,
  levelorder:
`// level by level, using a QUEUE (array)
treeNode* nodeQueue[100];
int first = 0, last = 0;
nodeQueue[last++] = root;
while (first < last) {
    treeNode* temp = nodeQueue[first++];
    visitNode(temp);
    if (temp->left != NULL)  nodeQueue[last++] = temp->left;
    if (temp->right != NULL) nodeQueue[last++] = temp->right;
}`,

  head:
`// linked_list.h  —  insertAtHead   O(1)
node* newNode = new node;
newNode->value = value;
newNode->next = head;
head = newNode;`,
  tail:
`// linked_list.h  —  insertAtTail   O(n)
node* newNode = new node;
newNode->value = value;
newNode->next = NULL;

node* temp = head;
while (temp->next != NULL)
    temp = temp->next;      // walk to the last node
temp->next = newNode;`,
  at:
`// linked_list.h  —  insertAtPosition
node* temp = head;
for (int i = 1; i < position; i++)
    temp = temp->next;      // stop BEFORE the position

node* newNode = new node;
newNode->value = value;
newNode->next = temp->next; // 1. point to the rest
temp->next = newNode;       // 2. link it in`,
  delete_ll:
`// linked_list.h  —  deleteValue
if (head->value == value) {         // first node
    node* temp = head;
    head = head->next;
    delete temp;
    return;
}
node* temp = head;
while (temp->next != NULL) {
    if (temp->next->value == value) {
        node* toDelete = temp->next;
        temp->next = toDelete->next;  // skip it
        delete toDelete;
        return;
    }
    temp = temp->next;
}`,
  search_ll:
`// linked_list.h  —  searchValue
node* temp = head;
int position = 0;
while (temp != NULL) {
    if (temp->value == value)
        return;              // found at position
    temp = temp->next;
    position++;
}
// not found`,
  reverse:
`// linked_list.h  —  reverseList
node* prev = NULL;
node* temp = head;
node* nextNode = NULL;
while (temp != NULL) {
    nextNode = temp->next;  // 1. remember the rest
    temp->next = prev;      // 2. flip the arrow
    prev = temp;            // 3. move prev forward
    temp = nextNode;        // 4. move temp forward
}
head = prev;`
};

/* ================= 4. TreeView: draws a tree on a canvas ================= */
const STATE_COLORS = {
  visit: '#d9a441', found: '#8fb573', new: '#b08968', del: '#c8553d', done: '#6b8f71',
  sel: '#d9a441', root: '#d9a441', parent: '#b08968', child: '#8fb573', sib: '#6b8f71',
  anc: '#b08968', desc: '#8fb573', leaf: '#8fb573', internal: '#b08968', path: '#d9a441', node: '#e8dcc4'
};
const ALL_VIEWS = [];

class TreeView {
  constructor(canvas, height, opts = {}) {
    this.canvas = canvas; this.height = height; this.opts = opts;
    this.W = 800; this.H = height; this.ctx = null;
    this.root = null; this.nodes = new Map();   // id -> node
    this.R = 22;
    this.edgeHL = new Set();                    // child ids whose edge (parent -> child) is highlighted
    this.onClick = null;
    ALL_VIEWS.push(this);
    canvas.addEventListener('pointerdown', e => {
      if (!this.onClick) return;
      const r = canvas.getBoundingClientRect();
      const x = e.clientX - r.left, y = e.clientY - r.top;
      for (const n of this.nodes.values()) if (Math.hypot(n.x - x, n.y - y) <= this.R + 4) return this.onClick(n);
    });
  }
  resize() { const f = fitCanvas(this.canvas, this.height); this.ctx = f.ctx; this.W = f.w; this.H = f.h; this.layout(); }

  // Rebuild from the JSON tree sent by C++.  Nodes keep their id, so they glide to new places.
  setTree(snap) {
    const old = this.nodes, fresh = new Map(), W = this.W;
    const build = (s, parent) => {
      if (!s) return null;
      let n = old.get(s.id);
      if (!n) n = { id: s.id, state: '', label: '', x: parent ? parent.x : W / 2, y: parent ? parent.y : -30 };
      n.v = s.v; n.parent = parent;
      fresh.set(s.id, n);
      n.left = build(s.l, n);
      n.right = build(s.r, n);
      return n;
    };
    this.root = build(snap, null);
    this.nodes = fresh;
    const height = n => { if (!n) return 0; n.h = 1 + Math.max(height(n.left), height(n.right)); return n.h; };
    height(this.root);
    this.layout();
  }
  // x = inorder position (smaller values further left), y = depth
  layout() {
    const count = this.nodes.size;
    if (!count) return;
    const spacing = this.W / (count + 1);
    this.R = Math.max(12, Math.min(22, spacing / 2.4));
    const gap = Math.min(85, (this.H - 80) / Math.max(1, this.root.h - 1));
    let i = 0;
    const walk = (n, d) => {
      if (!n) return;
      walk(n.left, d + 1);
      n.tx = spacing * ++i; n.ty = 45 + d * gap; n.depth = d;
      walk(n.right, d + 1);
    };
    walk(this.root, 0);
  }
  setHL(map = {}) { for (const n of this.nodes.values()) n.state = map[n.id] || ''; }
  clearAll() { for (const n of this.nodes.values()) { n.state = ''; n.label = ''; } this.edgeHL.clear(); }

  draw() {
    if (!this.ctx || !this.canvas.offsetParent) return;   // hidden page: skip
    const ctx = this.ctx, R = this.R, dim = this.opts.dim && [...this.nodes.values()].some(n => n.state);
    ctx.clearRect(0, 0, this.W, this.H);
    for (const n of this.nodes.values()) { n.x += (n.tx - n.x) * 0.14; n.y += (n.ty - n.y) * 0.14; }

    for (const n of this.nodes.values()) {             // edges
      if (!n.parent) continue;
      const hot = this.edgeHL.has(n.id) || (n.state === 'visit' && n.parent.state === 'visit');
      ctx.strokeStyle = hot ? '#d9a441' : '#4a453d';
      ctx.lineWidth = hot ? 4.5 : 2.5;
      ctx.globalAlpha = dim && !hot ? 0.35 : 1;
      ctx.beginPath(); ctx.moveTo(n.parent.x, n.parent.y); ctx.lineTo(n.x, n.y); ctx.stroke();
    }
    for (const n of this.nodes.values()) {             // nodes
      const fill = STATE_COLORS[n.state] || '#e8dcc4';
      ctx.globalAlpha = dim && !n.state ? 0.3 : 1;
      if (n.state && n.state !== 'node') { ctx.shadowColor = fill; ctx.shadowBlur = 18; }
      circle(ctx, n.x, n.y, R, fill, n.state === 'sel' ? '#ffffff' : 'rgba(255,255,255,.35)', n.state === 'sel' ? 3.5 : 2);
      ctx.shadowBlur = 0;
      text(ctx, n.v, n.x, n.y + 1, Math.round(R * 0.75));
      const showBf = typeof this.opts.showBf === 'function' ? this.opts.showBf() : this.opts.showBf;
      if (n.label) text(ctx, n.label, n.x, n.y + R + 11, 12, '#e8dcc4', 'bold');
      else if (showBf && R >= 15) {
        const bf = (n.left ? n.left.h : 0) - (n.right ? n.right.h : 0);
        text(ctx, 'bf ' + bf, n.x, n.y + R + 10, 10, '#a39e93', 'normal');
      }
    }
    ctx.globalAlpha = 1;
    if (!this.root) text(ctx, this.opts.empty || 'Tree is empty', this.W / 2, this.H / 2, 16, '#a39e93', 'normal');
  }
}
(function loop() { for (const v of ALL_VIEWS) v.draw(); requestAnimationFrame(loop); })();

/* ================= 5. TREE BASICS PAGE ================= */
(function TreeBasics() {
  const view = new TreeView($('#basicsCanvas'), 440, { dim: true, empty: 'Press "Load sample tree" to begin' });
  let info = null;          // last reply from /api/tree/info
  let selId = null;         // selected node id
  let term = 'node';        // selected term

  const byId = () => Object.fromEntries(info.nodes.map(n => [n.id, n]));
  const val = id => byId()[id].v;
  const list = ids => ids.length ? ids.map(val).join(', ') : 'none';

  // Each term: short card text, a definition, and what to highlight
  const TERMS = [
    { key: 'node', name: 'Node', card: 'One element of the tree',
      def: 'A node is one element of the tree. It stores a value (data) and links (pointers) to its children.',
      show: (s, sum) => { all(n => 'node'); return `This tree has <b>${sum.size}</b> nodes. In C++ each one is a <code>treeNode</code> with <code>value</code>, <code>left</code> and <code>right</code>.`; } },
    { key: 'root', name: 'Root', card: 'The top node, has no parent',
      def: 'The root is the topmost node. It is the only node with no parent, and every path starts from it.',
      show: () => { mark(info.rootId, 'root'); return `The root is <b>${val(info.rootId)}</b>. In C++ the tree keeps a pointer to it: <code>treeNode* root</code>.`; } },
    { key: 'edge', name: 'Edge', card: 'A link between parent and child',
      def: 'An edge is the connection (link) between a parent and a child. In C++ an edge is simply a pointer: left or right.',
      show: (s, sum) => { info.nodes.forEach(n => n.parent != null && view.edgeHL.add(n.id)); return `<b>${sum.size}</b> nodes are joined by <b>${sum.edges}</b> edges. A tree with n nodes always has <b>n − 1</b> edges.`; } },
    { key: 'parent', name: 'Parent', card: 'The node directly above',
      def: 'The parent of a node is the node directly above it, connected by one edge.',
      show: s => { mark(s.id, 'sel'); if (s.parent == null) return `<b>${s.v}</b> is the root, so it has <b>no parent</b>.`; mark(s.parent, 'parent'); view.edgeHL.add(s.id); return `The parent of <b>${s.v}</b> is <b>${val(s.parent)}</b>.`; } },
    { key: 'child', name: 'Child', card: 'A node directly below',
      def: 'A child is a node directly below another node. In a binary tree a node has at most 2 children: left and right.',
      show: s => { mark(s.id, 'sel'); s.children.forEach(c => { mark(c, 'child'); view.edgeHL.add(c); }); return s.children.length ? `The children of <b>${s.v}</b> are <b>${list(s.children)}</b>.` : `<b>${s.v}</b> has <b>no children</b>, so it is a leaf.`; } },
    { key: 'sib', name: 'Siblings', card: 'Nodes with the same parent',
      def: 'Siblings are nodes that share the same parent.',
      show: s => { mark(s.id, 'sel'); s.siblings.forEach(c => mark(c, 'sib')); return s.siblings.length ? `<b>${s.v}</b> and <b>${list(s.siblings)}</b> are siblings (same parent ${val(s.parent)}).` : `<b>${s.v}</b> has <b>no sibling</b>.`; } },
    { key: 'leaf', name: 'Leaf', card: 'A node with no children',
      def: 'A leaf (external node) is a node with no children. Both its left and right pointers are NULL.',
      show: () => { const L = info.nodes.filter(n => n.leaf); L.forEach(n => mark(n.id, 'leaf')); return `This tree has <b>${L.length}</b> leaves: <b>${L.map(n => n.v).join(', ')}</b>.`; } },
    { key: 'internal', name: 'Internal node', card: 'A node with at least one child',
      def: 'An internal node is any node that has at least one child. Every node that is not a leaf is internal.',
      show: () => { const I = info.nodes.filter(n => !n.leaf); I.forEach(n => mark(n.id, 'internal')); return `Internal nodes: <b>${I.map(n => n.v).join(', ') || 'none'}</b> (${I.length}).`; } },
    { key: 'anc', name: 'Ancestors', card: 'Everything on the way up',
      def: 'The ancestors of a node are all the nodes on the path from it up to the root: its parent, grandparent and so on.',
      show: s => { mark(s.id, 'sel'); s.ancestors.forEach(a => mark(a, 'anc')); s.path.forEach(id => id !== info.rootId && view.edgeHL.add(id)); return s.ancestors.length ? `Ancestors of <b>${s.v}</b>: <b>${list(s.ancestors)}</b>.` : `<b>${s.v}</b> is the root, so it has <b>no ancestors</b>.`; } },
    { key: 'desc', name: 'Descendants', card: 'Everything below a node',
      def: 'The descendants of a node are all the nodes below it: its children, their children and so on.',
      show: s => { mark(s.id, 'sel'); s.descendants.forEach(d => { mark(d, 'desc'); view.edgeHL.add(d); }); return s.descendants.length ? `Descendants of <b>${s.v}</b>: <b>${list(s.descendants)}</b>.` : `<b>${s.v}</b> is a leaf, so it has <b>no descendants</b>.`; } },
    { key: 'subtree', name: 'Subtree', card: 'A node plus all below it',
      def: 'A subtree is a node together with all of its descendants. Every node is the root of its own subtree.',
      show: s => { mark(s.id, 'sel'); s.descendants.forEach(d => { mark(d, 'desc'); view.edgeHL.add(d); }); return `The subtree rooted at <b>${s.v}</b> has <b>${s.subtreeSize}</b> node${s.subtreeSize > 1 ? 's' : ''}.`; } },
    { key: 'path', name: 'Path', card: 'Sequence of nodes joined by edges',
      def: 'A path is a sequence of nodes where each pair is joined by an edge. Its length is the number of edges.',
      show: s => { s.path.forEach(id => { mark(id, 'path'); if (id !== info.rootId) view.edgeHL.add(id); }); return `Path from root to <b>${s.v}</b>: <b>${s.path.map(val).join(' → ')}</b> (length ${s.path.length - 1}).`; } },
    { key: 'depth', name: 'Depth', card: 'Edges from the root down to a node',
      def: 'The depth of a node is the number of edges from the root to that node. The root has depth 0.',
      show: s => { info.nodes.forEach(n => (view.nodes.get(n.id).label = 'd=' + n.depth)); s.path.forEach(id => { mark(id, 'path'); if (id !== info.rootId) view.edgeHL.add(id); }); mark(s.id, 'sel'); return `Depth of <b>${s.v}</b> = <b>${s.depth}</b> (count the gold edges from the root).`; } },
    { key: 'height', name: 'Height', card: 'Longest path down to a leaf',
      def: 'The height of a node is the number of edges on the longest path from it down to a leaf. A leaf has height 0. The height of the tree is the height of the root.',
      show: (s, sum) => {
        const B = byId();
        info.nodes.forEach(n => (view.nodes.get(n.id).label = 'h=' + n.height));
        mark(s.id, 'sel');
        let cur = view.nodes.get(s.id);                       // follow the taller child down
        while (cur.left || cur.right) {
          const next = !cur.right ? cur.left : !cur.left ? cur.right : (B[cur.left.id].height >= B[cur.right.id].height ? cur.left : cur.right);
          view.edgeHL.add(next.id); mark(next.id, 'path'); cur = next;
        }
        return `Height of <b>${s.v}</b> = <b>${s.height}</b>. Height of the whole tree = <b>${sum.height}</b>.`;
      } },
    { key: 'level', name: 'Level', card: 'All nodes at the same depth',
      def: 'A level is the set of all nodes at the same depth. The root is level 0, its children level 1, and so on. (Some books start counting at 1.)',
      show: s => { info.nodes.forEach(n => { view.nodes.get(n.id).label = 'L' + n.depth; if (n.depth === s.depth) mark(n.id, 'sel'); }); const same = info.nodes.filter(n => n.depth === s.depth).map(n => n.v); return `<b>${s.v}</b> is on level <b>${s.depth}</b> with: <b>${same.join(', ')}</b>. Level ${s.depth} can hold at most ${2 ** s.depth} nodes.`; } },
    { key: 'degree', name: 'Degree', card: 'Number of children of a node',
      def: 'The degree of a node is the number of children it has. In a binary tree the degree is 0, 1 or 2.',
      show: s => { info.nodes.forEach(n => (view.nodes.get(n.id).label = 'deg ' + n.degree)); mark(s.id, 'sel'); s.children.forEach(c => { mark(c, 'child'); view.edgeHL.add(c); }); return `Degree of <b>${s.v}</b> = <b>${s.degree}</b>.`; } },
  ];

  function mark(id, state) { const n = view.nodes.get(id); if (n) n.state = state; }
  function all(fn) { for (const n of view.nodes.values()) n.state = fn(n); }

  // ---- build the term cards ----
  $('#terms').innerHTML = TERMS.map(t => `<button class="term" data-term="${t.key}"><b>${t.name}</b><span>${t.card}</span></button>`).join('');
  $$('#terms .term').forEach(b => b.addEventListener('click', () => showTerm(b.dataset.term)));

  function showTerm(key) {
    term = key;
    $$('#terms .term').forEach(b => b.classList.toggle('active', b.dataset.term === key));
    const t = TERMS.find(x => x.key === key);
    $('#explainTitle').textContent = t.name;
    $('#explainDef').textContent = t.def;
    view.clearAll();
    if (!info || !info.selected) { $('#explainEx').innerHTML = 'Load a tree to see an example.'; return; }
    $('#explainEx').innerHTML = t.show(info.selected, info.summary);
  }

  function renderCard() {
    const s = info.selected;
    if (!s) { $('#selVal').textContent = '—'; $('#selProps').innerHTML = ''; return; }
    $('#selVal').textContent = s.v;
    const rows = [
      ['Root?', s.isRoot ? 'Yes' : 'No', 'root'],
      ['Leaf?', s.isLeaf ? 'Yes' : 'No', 'leaf'],
      ['Parent', s.parent == null ? 'none' : val(s.parent), 'parent'],
      ['Children', list(s.children), 'child'],
      ['Siblings', list(s.siblings), 'sib'],
      ['Ancestors', list(s.ancestors), 'anc'],
      ['Descendants', s.descendants.length, 'desc'],
      ['Subtree size', s.subtreeSize, 'subtree'],
      ['Depth', s.depth, 'depth'],
      ['Height', s.height, 'height'],
      ['Level', s.depth, 'level'],
      ['Degree', s.degree, 'degree'],
    ];
    $('#selProps').innerHTML = rows.map(r => `<tr data-term="${r[2]}"><td>${r[0]}</td><td>${r[1]}</td></tr>`).join('');
    $$('#selProps tr').forEach(tr => tr.addEventListener('click', () => showTerm(tr.dataset.term)));
    const m = info.summary;
    $('#basicsStats').innerHTML = `Nodes: <b>${m.size}</b> · Edges: <b>${m.edges}</b> · Height: <b>${Math.max(m.height, 0)}</b> · Leaves: <b>${m.leaves}</b> · Internal: <b>${m.internal}</b>`;
  }

  // Ask C++ for everything about the selected node
  async function refresh() {
    let d = await api('/api/tree/info?id=' + (selId ?? -1));
    if (!d.selected && d.rootId != null) {                 // nothing selected yet: pick a good default
      const pick = d.nodes.find(n => n.depth === 1 && !n.leaf) || d.nodes.find(n => n.id === d.rootId);
      selId = pick.id;
      d = await api('/api/tree/info?id=' + selId);
    }
    info = d;
    view.setTree(d.tree);
    renderCard();
    showTerm(term);
  }

  view.onClick = n => { if (busy) return; selId = n.id; refresh().catch(() => {}); };
  $('#basicsSample').addEventListener('click', () => run(async () => { await api('/api/tree/sample'); selId = null; await refresh(); }));
  $('#basicsRandom').addEventListener('click', () => run(async () => { await api('/api/tree/random'); selId = null; await refresh(); }));

  views.basics = {
    onShow: () => { view.resize(); refresh().catch(() => {}); },
    onResize: () => view.resize()
  };
})();

/* ================= 6. BST & AVL PAGE ================= */
(function TreePage() {
  const log = makeLogger('#treeLog');
  let mode = 'avl';
  const view = new TreeView($('#treeCanvas'), 480, { showBf: () => mode === 'avl', empty: 'Tree is empty — type a value and press Insert' });

  function stats(d) {
    const s = d.stats;
    mode = d.mode; $('#treeMode').value = d.mode;
    $('#treeStats').innerHTML = `Mode: <b>${d.mode.toUpperCase()}</b> · Nodes: <b>${s.size}</b> · Height: <b>${Math.max(s.height, 0)}</b> · Leaves: <b>${s.leaves}</b> · ` +
      `Balanced: <b style="color:${s.balanced ? '#8fb573' : '#c8553d'}">${s.balanced ? 'Yes' : 'No'}</b>`;
  }

  // Play the steps that C++ recorded
  async function play(d) {
    try {
      for (const s of d.steps) {
        if ('tree' in s) view.setTree(s.tree);
        view.setHL(s.hl);
        log.add(s.msg, s.cls);
        if (s.out) $('#treeOut').innerHTML = s.out.replace(/->/g, '→');
        await wait('tree' in s ? 1.3 : 1);
      }
    } finally {                                   // always end on the final tree (even after Stop)
      view.setTree(d.tree); view.setHL({}); stats(d);
    }
  }

  function readVal() {
    const v = parseInt($('#treeVal').value, 10);
    if (isNaN(v)) { toast('Type a number first'); return null; }
    return v;
  }

  $$('[data-tree]').forEach(btn => btn.addEventListener('click', () => {
    const a = btn.dataset.tree;
    if (a === 'insert' || a === 'delete' || a === 'search') {
      const v = readVal(); if (v === null) return;
      $('#treeVal').value = ''; $('#treeVal').focus();
      run(async () => {
        $('#treeCode').textContent = CODE[a];
        const d = await api(`/api/tree/${a}?v=${v}`);
        if (a === 'insert' && d.steps.some(s => /case/.test(s.msg))) $('#treeCode').textContent = CODE.rotate;
        await play(d);
      });
    } else if (['inorder', 'preorder', 'postorder', 'levelorder'].includes(a)) {
      run(async () => { $('#treeCode').textContent = CODE[a]; await play(await api('/api/tree/traverse?type=' + a)); });
    } else if (a === 'random') {
      run(async () => play(await api('/api/tree/random')));
    } else if (a === 'clear') {
      run(async () => { log.clear(); $('#treeOut').textContent = '—'; await play(await api('/api/tree/clear')); });
    }
  }));
  $('#treeVal').addEventListener('keydown', e => { if (e.key === 'Enter') $('[data-tree=insert]').click(); });
  $('#treeMode').addEventListener('change', e => run(async () => play(await api('/api/tree/mode?m=' + e.target.value))));

  views.tree = {
    onShow: () => { view.resize(); if (!busy) api('/api/tree/state').then(d => { view.setTree(d.tree); stats(d); }).catch(() => {}); },
    onResize: () => view.resize()
  };
})();

/* ================= 7. STACK & QUEUE PAGE ================= */
(function StackQueuePage() {
  const sBox = $('#stackBox'), qBox = $('#queueBox');
  const log = makeLogger('#sqLog');

  function cell(v) { const d = document.createElement('div'); d.className = 'cell'; d.textContent = v; return d; }

  function renderStack(st, animateTop = false) {
    sBox.innerHTML = '';
    $('#stackInfo').textContent = `top = ${st.top}`;
    if (!st.items.length) { sBox.innerHTML = '<span class="empty-hint">Empty stack<br>(top = -1)</span>'; return; }
    st.items.forEach((v, i) => {
      const c = cell(v);
      if (i === st.items.length - 1) { c.dataset.tag = '← TOP'; if (animateTop) c.classList.add('enter'); }
      sBox.appendChild(c);
    });
  }
  function renderQueue(q, animateRear = false) {
    qBox.innerHTML = '';
    $('#queueInfo').textContent = `front = ${q.front} · rear = ${q.rear} · size = ${q.size}`;
    if (!q.items.length) qBox.innerHTML = '<span class="empty-hint">Empty queue</span>';
    q.items.forEach((v, i) => {
      const c = cell(v), tags = [];
      if (i === 0) tags.push('FRONT');
      if (i === q.items.length - 1) { tags.push('REAR'); if (animateRear) c.classList.add('enter'); }
      c.dataset.tag = tags.join(' / ');
      qBox.appendChild(c);
    });
    // the raw circular array inside C++
    $('#queueRaw').innerHTML = q.slots.map((v, i) => {
      const mk = [q.size && i === q.front ? 'F' : '', q.size && i === q.rear ? 'R' : ''].filter(Boolean).join(' ');
      return `<div class="slot ${v === null ? '' : 'filled'}"><div class="mk">${mk}</div><div class="box">${v === null ? '·' : v}</div><div class="idx">[${i}]</div></div>`;
    }).join('');
  }
  function render(d, anim) {
    renderStack(d.stack, anim === 'push');
    renderQueue(d.queue, anim === 'enqueue');
  }

  async function op(name) {
    let url = {
      push: '/api/stack/push', pop: '/api/stack/pop', peek: '/api/stack/peek',
      enqueue: '/api/queue/enqueue', dequeue: '/api/queue/dequeue', front: '/api/queue/front', clear: '/api/sq/clear'
    }[name];
    if (name === 'push' || name === 'enqueue') {
      const raw = parseInt($('#sqVal').value, 10);
      url += '?v=' + (isNaN(raw) ? randInt(1, 99) : raw);
      $('#sqVal').value = '';
    }
    const d = await api(url);
    if (d.anim === 'pop' && sBox.lastElementChild && sBox.lastElementChild.classList.contains('cell')) {
      sBox.lastElementChild.classList.add('leave'); await sleep(380);
    }
    if (d.anim === 'dequeue' && qBox.firstElementChild && qBox.firstElementChild.classList.contains('cell')) {
      qBox.firstElementChild.classList.add('leave'); await sleep(380);
    }
    render(d, d.anim);
    log.add(d.msg, d.cls);
    if (d.anim === 'overflow' || d.anim === 'underflow') toast(d.msg);
    if (d.anim === 'peek' || d.anim === 'front') {
      const el = d.anim === 'peek' ? sBox.lastElementChild : qBox.firstElementChild;
      el.classList.add('peek'); await wait(1); el.classList.remove('peek');
    } else await sleep(300);
  }

  $$('[data-sq]').forEach(b => b.addEventListener('click', () => run(() => op(b.dataset.sq))));
  $('#sqVal').addEventListener('keydown', e => { if (e.key === 'Enter') run(() => op('push')); });

  views.stackqueue = { onShow: () => { if (!busy) api('/api/sq/state').then(d => render(d, 'none')).catch(() => {}); } };
})();

/* ================= 8. LINKED LIST PAGE ================= */
(function LinkedListPage() {
  const box = $('#llBox');
  const log = makeLogger('#llLog');

  // list = values from head, states = index -> colour, tags = index -> label
  function render(list, states = {}, tags = {}) {
    box.innerHTML = '';
    if (!list.length) { box.innerHTML = '<span class="null">HEAD → NULL (empty list)</span>'; return; }
    list.forEach((v, i) => {
      const node = document.createElement('div');
      node.className = 'll-node ' + (states[i] || '');
      const tag = [i === 0 ? 'HEAD' : '', tags[i] || ''].filter(Boolean).join(' · ');
      node.innerHTML = `${tag ? `<span class="tag">${tag}</span>` : ''}
        <div class="ll-cell"><span class="v">${v}</span><span class="p">next</span></div><div class="arrow"></div>`;
      box.appendChild(node);
    });
    const nul = document.createElement('span'); nul.className = 'null'; nul.textContent = 'NULL';
    box.appendChild(nul);
  }

  async function play(d) {
    try {
      for (const s of d.steps) {
        render(s.list, s.hl, s.tags);
        log.add(s.msg, s.cls);
        await wait(0.9);
      }
    } finally { render(d.list); }
  }

  $$('[data-ll]').forEach(b => b.addEventListener('click', () => {
    const a = b.dataset.ll;
    const codeKey = { delete: 'delete_ll', search: 'search_ll' }[a] || a;
    if (CODE[codeKey]) $('#llCode').textContent = CODE[codeKey];
    if (a === 'reverse' || a === 'clear') return run(async () => { if (a === 'clear') log.clear(); await play(await api('/api/list/' + a)); });
    const v = parseInt($('#llVal').value, 10);
    if (isNaN(v)) return toast('Type a value first');
    let url = `/api/list/${a}?v=${v}`;
    if (a === 'at') {
      const i = parseInt($('#llIdx').value, 10);
      if (isNaN(i)) return toast('Type an index too');
      url += '&i=' + i;
    }
    $('#llVal').value = '';
    run(async () => play(await api(url)));
  }));
  $('#llVal').addEventListener('keydown', e => { if (e.key === 'Enter') $('[data-ll=tail]').click(); });

  views.list = { onShow: () => { if (!busy) api('/api/list/state').then(d => render(d.list)).catch(() => {}); } };
})();

/* ================= START: check the backend ================= */
fetch('/api/ping').then(r => r.json()).then(() => setBackend(true)).catch(() => setBackend(false));
