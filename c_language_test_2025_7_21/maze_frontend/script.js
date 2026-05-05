// 迷宫与寻路（Canvas）
// 技术：递归回溯生成基础迷宫，再根据复杂度随机打通额外墙

const canvas = document.getElementById('mazeCanvas');
const ctx = canvas.getContext('2d');
const sizeSlider = document.getElementById('sizeSlider');
const complexSlider = document.getElementById('complexSlider');
const sizeVal = document.getElementById('sizeVal');
const complexVal = document.getElementById('complexVal');
const genBtn = document.getElementById('genBtn');
const solveBtn = document.getElementById('solveBtn');
const animateBtn = document.getElementById('animateBtn');
const clearBtn = document.getElementById('clearBtn');

let cols = parseInt(sizeSlider.value);
let complexity = parseInt(complexSlider.value);
let grid = [];
let cellSize;
let path = [];
let animating = false;

sizeSlider.oninput = () => { cols = parseInt(sizeSlider.value); sizeVal.textContent = cols; };
complexSlider.oninput = () => { complexity = parseInt(complexSlider.value); complexVal.textContent = complexity; };

// Cell representation: walls [top,right,bottom,left], visited
function makeGrid(n) {
    grid = [];
    for (let r = 0; r < n; r++) {
        const row = [];
        for (let c = 0; c < n; c++) {
            row.push({ r, c, w: [1, 1, 1, 1], visited: false });
        }
        grid.push(row);
    }
}

function neighbors(cell) {
    const n = grid.length;
    const res = [];
    const { r, c } = cell;
    if (r > 0) res.push(grid[r - 1][c]);
    if (c < n - 1) res.push(grid[r][c + 1]);
    if (r < n - 1) res.push(grid[r + 1][c]);
    if (c > 0) res.push(grid[r][c - 1]);
    return res;
}

function removeWall(a, b) {
    const dr = b.r - a.r;
    const dc = b.c - a.c;
    if (dr === -1) { a.w[0] = 0; b.w[2] = 0; }
    else if (dr === 1) { a.w[2] = 0; b.w[0] = 0; }
    else if (dc === -1) { a.w[3] = 0; b.w[1] = 0; }
    else if (dc === 1) { a.w[1] = 0; b.w[3] = 0; }
}

function generateMaze() {
    const n = cols;
    makeGrid(n);
    // recursive backtracker iterative
    const stack = [];
    const start = grid[0][0];
    start.visited = true;
    stack.push(start);
    while (stack.length) {
        const cell = stack[stack.length - 1];
        const neigh = neighbors(cell).filter(x => !x.visited);
        if (neigh.length) {
            const nx = neigh[Math.floor(Math.random() * neigh.length)];
            removeWall(cell, nx);
            nx.visited = true;
            stack.push(nx);
        } else {
            stack.pop();
        }
    }
    // add complexity: randomly knock walls
    const extra = Math.floor((complexity / 100) * n * n);
    for (let i = 0; i < extra; i++) {
        const r = Math.floor(Math.random() * n);
        const c = Math.floor(Math.random() * n);
        const cell = grid[r][c];
        const avail = neighbors(cell);
        if (avail.length) {
            const other = avail[Math.floor(Math.random() * avail.length)];
            removeWall(cell, other);
        }
    }
    // reset visited flags for pathfinding
    for (let r = 0; r < n; r++) for (let c = 0; c < n; c++) grid[r][c].visited = false;
    path = [];
    draw();
}

function draw() {
    const n = grid.length;
    ctx.clearRect(0, 0, canvas.width, canvas.height);
    // fit cells to canvas
    cellSize = Math.floor(Math.min(canvas.width, canvas.height) / n);
    const offsetX = Math.floor((canvas.width - cellSize * n) / 2);
    const offsetY = Math.floor((canvas.height - cellSize * n) / 2);

    ctx.fillStyle = '#111';
    ctx.fillRect(0, 0, canvas.width, canvas.height);

    ctx.strokeStyle = '#eee';
    ctx.lineWidth = Math.max(1, Math.floor(cellSize * 0.08));

    for (let r = 0; r < n; r++) {
        for (let c = 0; c < n; c++) {
            const cell = grid[r][c];
            const x = offsetX + c * cellSize;
            const y = offsetY + r * cellSize;
            // walls
            if (cell.w[0]) { ctx.beginPath(); ctx.moveTo(x, y); ctx.lineTo(x + cellSize, y); ctx.stroke(); }
            if (cell.w[1]) { ctx.beginPath(); ctx.moveTo(x + cellSize, y); ctx.lineTo(x + cellSize, y + cellSize); ctx.stroke(); }
            if (cell.w[2]) { ctx.beginPath(); ctx.moveTo(x + cellSize, y + cellSize); ctx.lineTo(x, y + cellSize); ctx.stroke(); }
            if (cell.w[3]) { ctx.beginPath(); ctx.moveTo(x, y + cellSize); ctx.lineTo(x, y); ctx.stroke(); }
        }
    }

    // draw entrance/exit
    ctx.fillStyle = '#2ecc71';
    ctx.fillRect(offsetX + 1, offsetY + 1, cellSize - 2, cellSize - 2);
    ctx.fillStyle = '#e74c3c';
    ctx.fillRect(offsetX + (n - 1) * cellSize + 1, offsetY + (n - 1) * cellSize + 1, cellSize - 2, cellSize - 2);

    // draw path if exists
    if (path && path.length) {
        ctx.fillStyle = 'rgba(52,152,219,0.7)';
        for (const p of path) {
            const x = offsetX + p.c * cellSize;
            const y = offsetY + p.r * cellSize;
            ctx.fillRect(x + cellSize * 0.2, y + cellSize * 0.2, cellSize * 0.6, cellSize * 0.6);
        }
    }
}

// BFS find shortest path
function findPath() {
    const n = grid.length; if (n === 0) return [];
    const start = grid[0][0], goal = grid[n - 1][n - 1];
    const q = [start];
    const prev = new Map();
    start.visited = true;
    while (q.length) {
        const u = q.shift();
        if (u === goal) break;
        // explore neighbors according to open walls
        const dirs = [[-1, 0], [0, 1], [1, 0], [0, -1]];
        for (let k = 0; k < 4; k++) {
            if (u.w[k] === 0) {
                const nr = u.r + dirs[k][0];
                const nc = u.c + dirs[k][1];
                if (nr >= 0 && nc >= 0 && nr < n && nc < n) {
                    const v = grid[nr][nc];
                    if (!v.visited) { v.visited = true; prev.set(v, u); q.push(v); }
                }
            }
        }
    }
    // reconstruct
    const out = [];
    if (!prev.has(goal) && start !== goal) { return out; }
    let cur = goal; out.push(cur);
    while (cur !== start) { cur = prev.get(cur); if (!cur) break; out.push(cur); }
    out.reverse();
    // reset visited
    for (let r = 0; r < n; r++) for (let c = 0; c < n; c++) grid[r][c].visited = false;
    path = out;
    draw();
    return out;
}

// animate the mouse along path
async function animateMouse() {
    if (!path || path.length === 0) return;
    animating = true;
    const n = grid.length;
    cellSize = Math.floor(Math.min(canvas.width, canvas.height) / n);
    const offsetX = Math.floor((canvas.width - cellSize * n) / 2);
    const offsetY = Math.floor((canvas.height - cellSize * n) / 2);
    for (let i = 0; i < path.length; i++) {
        if (!animating) break;
        draw();
        const p = path[i];
        // draw mouse as circle
        const x = offsetX + p.c * cellSize + cellSize / 2;
        const y = offsetY + p.r * cellSize + cellSize / 2;
        ctx.fillStyle = '#ffd166';
        ctx.beginPath(); ctx.arc(x, y, Math.max(4, cellSize * 0.18), 0, Math.PI * 2); ctx.fill();
        await new Promise(r => setTimeout(r, Math.max(20, 400 / Math.sqrt(cols))));
    }
    animating = false;
}

// event handlers
genBtn.onclick = () => { generateMaze(); };
solveBtn.onclick = () => { findPath(); };
animateBtn.onclick = () => { if (path.length) animateMouse(); };
clearBtn.onclick = () => { grid = []; path = []; ctx.clearRect(0, 0, canvas.width, canvas.height); };

// initial
sizeVal.textContent = cols; complexVal.textContent = complexity;
window.onload = () => { generateMaze(); };

// resize canvas adaptively
window.addEventListener('resize', () => { const sz = Math.min(window.innerWidth - 120, 800); canvas.width = sz; canvas.height = sz; draw(); });
// set initial canvas size
(function initCanvas() { const sz = Math.min(window.innerWidth - 120, 800); canvas.width = sz; canvas.height = sz; })();
