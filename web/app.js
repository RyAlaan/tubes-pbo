/* global createAMR */
(() => {
    'use strict';

    const W = 10;
    const H = 10;
    const SIZE = 600;

    const C = {
        bg: '#0b1220',
        robot: '#38bdf8',
        goal: '#22c55e',
        known: '#ef4444',
        hidden: '#a78bfa',
        path: '#fbbf24',
        trail: '#22d3ee',
    };

    const canvas = document.getElementById('peta');
    const ctx = canvas.getContext('2d');
    const dpr = Math.min(window.devicePixelRatio || 1, 2);
    canvas.width = SIZE * dpr;
    canvas.height = SIZE * dpr;
    ctx.scale(dpr, dpr);

    const cell = SIZE / W;

    const els = {
        run: document.getElementById('run'),
        reset: document.getElementById('reset'),
        demo: document.getElementById('demo'),
        play: document.getElementById('play'),
        step: document.getElementById('step'),
        speed: document.getElementById('speed'),
        speedOut: document.getElementById('speedOut'),
        baterai: document.getElementById('baterai'),
        bateraiOut: document.getElementById('bateraiOut'),
        showHidden: document.getElementById('showHidden'),
        mode: document.getElementById('mode'),
        batteryFill: document.getElementById('batteryFill'),
        batteryText: document.getElementById('batteryText'),
        statusText: document.getElementById('statusText'),
        log: document.getElementById('log'),
    };

    const state = {
        mode: 'hidden',
        known: new Set(['2,2']),
        hidden: new Set(['6,0', '7,0', '9,5']),
        goal: { x: 9, y: 9 },
        frames: [],
        index: 0,
        ok: true,
        playing: false,
        timer: null,
        speed: 4,
        showHidden: true,
    };

    let Module = null;
    let flashTimer = null;

    // ---------------------------------------------------------------- helpers
    const parseKey = (key) => key.split(',').map(Number);
    const inBounds = (x, y) => x >= 0 && x < W && y >= 0 && y < H;
    const clamp = (value, lo, hi) => Math.max(lo, Math.min(hi, value));

    function gridFromSets(...sets) {
        const grid = Array.from({ length: H }, () => Array(W).fill(0));
        for (const set of sets) {
            for (const key of set) {
                const [x, y] = parseKey(key);
                if (inBounds(x, y)) grid[y][x] = 1;
            }
        }
        return grid;
    }

    function countKnown(grid) {
        let total = 0;
        for (const row of grid) {
            for (const value of row) total += value ? 1 : 0;
        }
        return total;
    }

    function dedupe(frames) {
        const out = [];
        let last = null;
        for (const frame of frames) {
            const key = JSON.stringify(frame);
            if (key !== last) {
                out.push(frame);
                last = key;
            }
        }
        return out;
    }

    // ---------------------------------------------------------------- drawing
    function draw() {
        const frame = state.frames[state.index] || null;
        const known = frame ? frame.dikenal : gridFromSets(state.known);
        const nyata = frame ? frame.nyata : gridFromSets(state.known, state.hidden);
        const goal = frame ? { x: frame.tujuan[0], y: frame.tujuan[1] } : state.goal;
        const robot = frame ? { x: frame.x, y: frame.y } : { x: 0, y: 0 };
        const arahX = frame ? frame.arahX : 1;
        const arahY = frame ? frame.arahY : 0;

        ctx.clearRect(0, 0, SIZE, SIZE);
        ctx.fillStyle = C.bg;
        ctx.fillRect(0, 0, SIZE, SIZE);

        for (let y = 0; y < H; y++) {
            for (let x = 0; x < W; x++) {
                const px = x * cell;
                const py = y * cell;
                ctx.fillStyle = (x + y) % 2 === 0 ? '#0b1422' : '#0c1727';
                ctx.fillRect(px, py, cell, cell);

                if (known[y][x]) {
                    drawKnown(px, py);
                } else if (nyata[y][x] && state.showHidden) {
                    drawHidden(px, py);
                }
            }
        }

        drawGrid();
        if (frame) drawTrail(frame.jejak);
        if (frame) drawPath(frame);
        drawGoal(goal);
        drawRobot(robot, arahX, arahY);
    }

    function drawGrid() {
        ctx.save();
        ctx.strokeStyle = 'rgba(56, 189, 248, 0.10)';
        ctx.lineWidth = 1;
        for (let i = 0; i <= W; i++) {
            const p = i * cell;
            ctx.beginPath();
            ctx.moveTo(p, 0);
            ctx.lineTo(p, SIZE);
            ctx.stroke();
            ctx.beginPath();
            ctx.moveTo(0, p);
            ctx.lineTo(SIZE, p);
            ctx.stroke();
        }
        ctx.restore();
    }

    function drawKnown(px, py) {
        const pad = cell * 0.17;
        ctx.save();
        ctx.fillStyle = 'rgba(239, 68, 68, 0.20)';
        ctx.fillRect(px, py, cell, cell);
        ctx.strokeStyle = 'rgba(239, 68, 68, 0.95)';
        ctx.lineWidth = 2;
        ctx.strokeRect(px + pad, py + pad, cell - pad * 2, cell - pad * 2);
        ctx.beginPath();
        ctx.moveTo(px + pad, py + pad);
        ctx.lineTo(px + cell - pad, py + cell - pad);
        ctx.moveTo(px + cell - pad, py + pad);
        ctx.lineTo(px + pad, py + cell - pad);
        ctx.stroke();
        ctx.restore();
    }

    function drawHidden(px, py) {
        const pad = cell * 0.16;
        ctx.save();
        ctx.fillStyle = 'rgba(167, 139, 250, 0.10)';
        ctx.fillRect(px, py, cell, cell);
        ctx.setLineDash([5, 5]);
        ctx.strokeStyle = 'rgba(167, 139, 250, 0.72)';
        ctx.lineWidth = 1.5;
        ctx.strokeRect(px + pad, py + pad, cell - pad * 2, cell - pad * 2);
        ctx.setLineDash([]);
        ctx.fillStyle = 'rgba(196, 181, 253, 0.90)';
        ctx.font = `600 ${cell * 0.34}px ui-sans-serif, system-ui, sans-serif`;
        ctx.textAlign = 'center';
        ctx.textBaseline = 'middle';
        ctx.fillText('?', px + cell / 2, py + cell / 2 + 1);
        ctx.restore();
    }

    function drawTrail(jejak) {
        if (!jejak || jejak.length < 2) return;
        ctx.save();
        ctx.strokeStyle = 'rgba(34, 211, 238, 0.45)';
        ctx.lineWidth = Math.max(3, cell * 0.12);
        ctx.lineCap = 'round';
        ctx.lineJoin = 'round';
        ctx.beginPath();
        jejak.forEach(([x, y], i) => {
            const cx = (x + 0.5) * cell;
            const cy = (y + 0.5) * cell;
            if (i === 0) ctx.moveTo(cx, cy);
            else ctx.lineTo(cx, cy);
        });
        ctx.stroke();
        ctx.restore();
    }

    function drawPath(frame) {
        if (!frame.jalur || frame.jalur.length === 0) return;
        ctx.save();
        ctx.strokeStyle = 'rgba(251, 191, 36, 0.85)';
        ctx.lineWidth = 2.5;
        ctx.setLineDash([7, 6]);
        ctx.beginPath();
        ctx.moveTo((frame.x + 0.5) * cell, (frame.y + 0.5) * cell);
        for (const [x, y] of frame.jalur) {
            ctx.lineTo((x + 0.5) * cell, (y + 0.5) * cell);
        }
        ctx.stroke();
        ctx.restore();
    }

    function drawGoal(goal) {
        const cx = (goal.x + 0.5) * cell;
        const cy = (goal.y + 0.5) * cell;
        const r = cell * 0.28;
        ctx.save();
        ctx.strokeStyle = 'rgba(34, 197, 94, 0.95)';
        ctx.lineWidth = 3;
        ctx.beginPath();
        ctx.arc(cx, cy, r, 0, Math.PI * 2);
        ctx.stroke();
        ctx.beginPath();
        ctx.moveTo(cx - r * 0.55, cy);
        ctx.lineTo(cx + r * 0.55, cy);
        ctx.moveTo(cx, cy - r * 0.55);
        ctx.lineTo(cx, cy + r * 0.55);
        ctx.stroke();
        ctx.restore();
    }

    function drawRobot(robot, arahX, arahY) {
        const cx = (robot.x + 0.5) * cell;
        const cy = (robot.y + 0.5) * cell;
        const r = cell * 0.27;
        ctx.save();
        ctx.shadowColor = 'rgba(56, 189, 248, 0.90)';
        ctx.shadowBlur = 16;
        ctx.fillStyle = C.robot;
        ctx.beginPath();
        ctx.arc(cx, cy, r, 0, Math.PI * 2);
        ctx.fill();
        ctx.shadowBlur = 0;
        ctx.strokeStyle = '#04121f';
        ctx.lineWidth = Math.max(3, cell * 0.07);
        ctx.lineCap = 'round';
        ctx.beginPath();
        ctx.moveTo(cx, cy);
        ctx.lineTo(cx + arahX * r * 0.72, cy + arahY * r * 0.72);
        ctx.stroke();
        ctx.restore();
    }

    // -------------------------------------------------------------------- UI
    function renderUI() {
        const frame = state.frames[state.index] || null;
        const level = frame ? frame.baterai : Number(els.baterai.value);

        els.batteryFill.style.width = clamp(level, 0, 100) + '%';
        els.batteryFill.style.background =
            level <= 10 ? 'var(--red)' : level <= 20 ? 'var(--amber)' : 'var(--green)';
        els.batteryText.textContent = level.toFixed(1) + '%';

        els.play.textContent = state.playing ? 'Jeda' : 'Putar';
        els.play.disabled = state.frames.length === 0;
        els.step.disabled = state.frames.length === 0 || state.index >= state.frames.length - 1;
        els.statusText.textContent = statusFor(frame);
    }

    function statusFor(frame) {
        if (!Module) return 'Memuat WebAssembly…';
        if (!frame) return 'Siap. Atur peta lalu klik Jalankan.';

        const diTujuan = frame.x === frame.tujuan[0] && frame.y === frame.tujuan[1];
        if (frame.cutoff) {
            return `Baterai cut-off (${frame.baterai.toFixed(1)}%) — misi dihentikan di (${frame.x},${frame.y}).`;
        }
        if (diTujuan) return `Tujuan tercapai di (${frame.x},${frame.y}).`;
        if (!state.ok && state.index === state.frames.length - 1) {
            return 'Misi gagal — tidak ada jalur alternatif.';
        }
        if (frame.low) return 'Low battery — robot tetap berjalan sampai batas cut-off.';
        return `Menuju (${frame.tujuan[0]},${frame.tujuan[1]}) — frame ${state.index + 1}/${state.frames.length}.`;
    }

    function addLog(text) {
        const item = document.createElement('div');
        item.className = 'log-item';
        item.textContent = text;
        els.log.prepend(item);
        while (els.log.children.length > 8) {
            els.log.lastElementChild.remove();
        }
    }

    function logMessage(frame, prev) {
        if (!prev) return `Rencana awal: ${frame.jalur.length} langkah.`;
        if (countKnown(frame.dikenal) > countKnown(prev.dikenal)) {
            return `Rintangan baru terdeteksi → replan (${frame.jalur.length} langkah).`;
        }
        if (frame.x !== prev.x || frame.y !== prev.y) {
            return `Langkah ke (${frame.x},${frame.y}) · baterai ${frame.baterai.toFixed(1)}%.`;
        }
        return `Replan: ${frame.jalur.length} langkah tersisa.`;
    }

    function flash(text) {
        clearTimeout(flashTimer);
        els.statusText.textContent = text;
        flashTimer = setTimeout(renderUI, 1600);
    }

    // ------------------------------------------------------------- playback
    function advance() {
        if (state.index >= state.frames.length - 1) return false;
        const prev = state.frames[state.index];
        state.index += 1;
        addLog(logMessage(state.frames[state.index], prev));
        draw();
        renderUI();
        return true;
    }

    function schedule() {
        clearInterval(state.timer);
        state.timer = setInterval(() => {
            const moved = advance();
            if (!moved || state.index >= state.frames.length - 1) stop();
        }, 1000 / state.speed);
        renderUI();
    }

    function stop() {
        state.playing = false;
        if (state.timer) clearInterval(state.timer);
        state.timer = null;
        renderUI();
    }

    function togglePlay() {
        if (state.frames.length === 0) return;
        if (state.playing) {
            stop();
            return;
        }
        if (state.index >= state.frames.length - 1) {
            state.index = 0;
            els.log.replaceChildren();
            addLog(logMessage(state.frames[0], null));
            draw();
        }
        state.playing = true;
        schedule();
    }

    function resetSimulation() {
        stop();
        state.frames = [];
        state.index = 0;
        state.ok = true;
        els.log.replaceChildren();
        draw();
        renderUI();
    }

    function loadDemo() {
        state.known = new Set(['2,2']);
        state.hidden = new Set(['6,0', '7,0', '9,5']);
        state.goal = { x: 9, y: 9 };
        els.baterai.value = '100';
        els.bateraiOut.textContent = '100%';
        resetSimulation();
    }

    // ------------------------------------------------------------------- run
    async function runSimulation() {
        if (!Module) return;
        stop();

        state.frames = [];
        state.index = 0;
        state.ok = true;
        els.log.replaceChildren();
        draw();
        renderUI();

        els.run.disabled = true;
        els.run.textContent = 'Menghitung…';
        els.play.disabled = true;
        els.step.disabled = true;
        els.statusText.textContent = 'Menjalankan C++ di WebAssembly…';

        // Beri browser kesempatan menggambar status sebelum C++ berjalan sinkron.
        await new Promise((resolve) => requestAnimationFrame(resolve));

        let sim = null;
        try {
            const battery = Number(els.baterai.value);
            sim = new Module.Simulasi(W, H, battery);
            sim.setTujuan(state.goal.x, state.goal.y);

            for (const key of state.known) {
                const [x, y] = parseKey(key);
                sim.tambahRintangan(x, y);
            }
            for (const key of state.hidden) {
                const [x, y] = parseKey(key);
                sim.tambahRintanganTersembunyi(x, y);
            }

            const result = JSON.parse(sim.jalankan());
            state.frames = dedupe(result.frames || []);
            state.ok = Boolean(result.ok);
            state.index = 0;

            els.log.replaceChildren();
            if (state.frames.length) addLog(logMessage(state.frames[0], null));

            draw();
            renderUI();

            if (state.frames.length > 1) {
                state.playing = true;
                schedule();
            }
        } catch (err) {
            console.error(err);
            els.statusText.textContent =
                'Gagal menjalankan simulasi: ' + (err && err.message ? err.message : err);
        } finally {
            if (sim) {
                try {
                    sim.delete();
                } catch (_) {
                    /* objek sudah dibersihkan */
                }
            }
            els.run.disabled = false;
            els.run.textContent = 'Jalankan';
        }
    }

    // ---------------------------------------------------------------- events
    function onCanvasClick(event) {
        const rect = canvas.getBoundingClientRect();
        const x = Math.floor(((event.clientX - rect.left) / rect.width) * W);
        const y = Math.floor(((event.clientY - rect.top) / rect.height) * H);
        if (!inBounds(x, y)) return;

        if (state.frames.length) resetSimulation();

        if (x === 0 && y === 0) {
            flash('Sel start (0,0) tidak bisa diubah.');
            return;
        }

        const key = `${x},${y}`;

        if (state.mode === 'tujuan') {
            state.goal = { x, y };
            state.known.delete(key);
            state.hidden.delete(key);
        } else {
            if (x === state.goal.x && y === state.goal.y) {
                flash('Sel tujuan tidak bisa dijadikan rintangan.');
                return;
            }
            const target = state.mode === 'hidden' ? state.hidden : state.known;
            const other = state.mode === 'hidden' ? state.known : state.hidden;
            if (target.has(key)) {
                target.delete(key);
            } else {
                target.add(key);
                other.delete(key);
            }
        }

        draw();
        renderUI();
    }

    function bindEvents() {
        els.run.addEventListener('click', runSimulation);
        els.play.addEventListener('click', togglePlay);
        els.step.addEventListener('click', () => {
            if (state.playing) stop();
            if (state.frames.length) advance();
        });
        els.reset.addEventListener('click', resetSimulation);
        els.demo.addEventListener('click', loadDemo);

        els.speed.addEventListener('input', () => {
            state.speed = Number(els.speed.value);
            els.speedOut.textContent = state.speed + ' fps';
            if (state.playing) schedule();
        });

        els.baterai.addEventListener('input', () => {
            els.bateraiOut.textContent = els.baterai.value + '%';
            if (state.frames.length === 0) renderUI();
        });

        els.showHidden.addEventListener('change', () => {
            state.showHidden = els.showHidden.checked;
            draw();
        });

        els.mode.addEventListener('click', (event) => {
            const btn = event.target.closest('button[data-mode]');
            if (!btn) return;
            state.mode = btn.dataset.mode;
            for (const child of els.mode.children) {
                child.classList.toggle('active', child === btn);
            }
        });

        canvas.addEventListener('click', onCanvasClick);

        window.addEventListener('keydown', (event) => {
            if (event.target.closest('input, button')) return;
            if (event.code === 'Space') {
                event.preventDefault();
                togglePlay();
            } else if (event.code === 'ArrowRight') {
                event.preventDefault();
                if (state.playing) stop();
                if (state.frames.length) advance();
            }
        });
    }

    // ------------------------------------------------------------------ boot
    async function boot() {
        try {
            if (typeof createAMR !== 'function') {
                throw new Error('amr.js belum termuat. Jalankan ./web/build.sh dulu.');
            }
            Module = await createAMR();
            els.run.disabled = false;
            renderUI();
        } catch (err) {
            console.error(err);
            els.statusText.textContent =
                'Gagal memuat WebAssembly: ' + (err && err.message ? err.message : err);
        }
    }

    bindEvents();
    draw();
    renderUI();
    boot();
})();
