void
fibonacci(Monitor *mon, int s) {
	unsigned int i, n, nx, ny, nw, nh;
	unsigned int go = gappout, gi = gappin;
	Client *c;

	for (n = 0, c = nexttiled(mon->clients); c; c = nexttiled(c->next), n++);
	if (n == 0)
		return;

	nx = mon->wx + go;
	ny = mon->wy + go;
	nw = (mon->ww > 2 * go) ? mon->ww - 2 * go : mon->ww;
	nh = (mon->wh > 2 * go) ? mon->wh - 2 * go : mon->wh;

	for (i = 0, c = nexttiled(mon->clients); c; c = nexttiled(c->next), i++) {
		unsigned int cw, ch, cx, cy;
		if (i == n - 1) {
			/* Last window fills remaining space */
			cx = nx; cy = ny; cw = nw; ch = nh;
		} else if ((i % 2) == 0) {
			/* Split vertically (left | right) */
			unsigned int split = (i == 0) ? (unsigned int)((nw - gi) * mon->mfact) : (nw - gi) / 2;
			if (!s && (i % 4) == 2) {
				/* spiral puts child on right */
				cx = nx + (nw - split);
				cy = ny;
				cw = split;
				ch = nh;
				nw = nw - split - gi;
			} else {
				cx = nx;
				cy = ny;
				cw = split;
				ch = nh;
				nx += split + gi;
				nw = (nw > split + gi) ? (nw - split - gi) : 1;
			}
		} else {
			/* Split horizontally (top / bottom) */
			unsigned int split = (nh - gi) / 2;
			if (!s && (i % 4) == 3) {
				/* spiral puts child on bottom */
				cx = nx;
				cy = ny + (nh - split);
				cw = nw;
				ch = split;
				nh = nh - split - gi;
			} else {
				cx = nx;
				cy = ny;
				cw = nw;
				ch = split;
				ny += split + gi;
				nh = (nh > split + gi) ? (nh - split - gi) : 1;
			}
		}
		resize(c, cx, cy,
			(cw > 2 * c->bw) ? cw - 2 * c->bw : 1,
			(ch > 2 * c->bw) ? ch - 2 * c->bw : 1,
			False);
	}
}

void
dwindle(Monitor *mon) {
	fibonacci(mon, 1);
}

void
spiral(Monitor *mon) {
	fibonacci(mon, 0);
}
