/* Auseklis X: dwm config for atlas (ink palette, retro, no gaps).
 * Colours/font/borderpx are defaults; atlas-theme overrides them via
 * xrdb (dwm.* resources, see resources[] below) and Super+F5 reloads. */

/* appearance */
static unsigned int borderpx  = 2;
static unsigned int gappin    = 6;    /* inner gap between windows (Hyprland parity) */
static unsigned int gappout   = 10;   /* outer gap around screen edge */
static unsigned int snap      = 32;
static const unsigned int systraypinning = 0;
static const unsigned int systrayonleft  = 0;
static const unsigned int systrayspacing = 4;
static const int systraypinningfailfirst = 1;
static const int showsystray  = 1;
static const int vertpad      = 0;   /* bar padding: none (retro) */
static const int sidepad      = 0;
static int showbar            = 1;
static int topbar             = 1;
static const char *fonts[]    = {
	"JetBrainsMono Nerd Font Propo:size=10",
	"Symbols Nerd Font:size=11",
};
static const char dmenufont[] = "JetBrainsMono Nerd Font Propo:size=10";

/* ink + vibrant bar accents */
static char normbg[]       = "#0c0e12";
static char normborder[]   = "#1f242d";
static char normfg[]       = "#d6d9dc";
static char selfg[]        = "#0a0c10";
static char selbg[]        = "#6fa3d6";
static char selborder[]    = "#6fa3d6";
static char tagoccfg[]     = "#e2e6ec";
static char tagoccbg[]     = "#131822";
static char tagemptyfg[]   = "#4b5263";
static char tagotherfg[]   = "#8ab6e0";
static char tagotherbg[]   = "#1c2636";
static char tagotherind[]  = "#9a95c8";
static char layoutfg[]     = "#b0abd6";
static char layoutbg[]     = "#151924";
static char titlefg[]      = "#eef1f5";
static char titlebg[]      = "#111620";
static char titleunfocfg[] = "#6c7380";
static const char *colors[][3] = {
	/*                     fg            bg          border      */
	[SchemeNorm]       = { normfg,       normbg,     normborder  },
	[SchemeSel]        = { selfg,        selbg,      selborder   },
	[SchemeTagOcc]     = { tagoccfg,     tagoccbg,   selbg       },
	[SchemeTagEmpty]   = { tagemptyfg,   normbg,     normborder  },
	[SchemeTagOther]   = { tagotherfg,   tagotherbg, tagotherind },
	[SchemeLayout]     = { layoutfg,     layoutbg,   normborder  },
	[SchemeTitle]      = { titlefg,      titlebg,    selbg       },
	[SchemeTitleUnfoc] = { titleunfocfg, normbg,     normborder  },
};

/* scratchpads */
typedef struct {
	const char *name;
	const void *cmd;
} Sp;
const char *spcmd1[] = { "st", "-n", "spterm", "-g", "140x38", NULL };
const char *spcmd2[] = { "st", "-n", "spbtop", "-g", "160x46", "-e", "btop", NULL };
static Sp scratchpads[] = {
	/* name       cmd */
	{ "spterm",   spcmd1 },   /* Super+`      (Hyprland special:scratch) */
	{ "spbtop",   spcmd2 },   /* Super+Ctrl+T */
};

/* tagging (10 shared workspaces matching Hyprland 1-9, 0) */
static const char *tags[] = { "1", "2", "3", "4", "5", "6", "7", "8", "9", "10" };

static const Rule rules[] = {
	/* class                        instance   title               tags mask  isfloating  monitor */
	{ "auseklis.popup",             NULL,      NULL,               0,         1,          -1 },
	{ "TUI.float",                  NULL,      NULL,               0,         1,          -1 },
	{ "org.auseklis.AudioPopup",    NULL,      NULL,               0,         1,          -1 },
	{ "org.auseklis.WifiPopup",     NULL,      NULL,               0,         1,          -1 },
	{ "org.auseklis.BtPopup",       NULL,      NULL,               0,         1,          -1 },
	{ "org.auseklis.NightPopup",    NULL,      NULL,               0,         1,          -1 },
	{ "org.auseklis.PowerPopup",    NULL,      NULL,               0,         1,          -1 },
	{ "org.auseklis.ProfilePopup",  NULL,      NULL,               0,         1,          -1 },
	{ "org.auseklis.RizePopup",     NULL,      NULL,               0,         1,          -1 },
	{ NULL,                         NULL,      "au-audio",         0,         1,          -1 },
	{ NULL,                         NULL,      "au-wifi",          0,         1,          -1 },
	{ NULL,                         NULL,      "au-bt",            0,         1,          -1 },
	{ NULL,                         NULL,      "au-night",         0,         1,          -1 },
	{ NULL,                         NULL,      "au-power",         0,         1,          -1 },
	{ NULL,                         NULL,      "au-profile",       0,         1,          -1 },
	{ NULL,                         NULL,      "au-rize",          0,         1,          -1 },
	{ NULL,                         NULL,      "auseklis-calendar",0,         1,          -1 },
	{ "pavucontrol",                NULL,      NULL,               0,         1,          -1 },
	{ ".blueman-manager-wrapped",   NULL,      NULL,               0,         1,          -1 },
	{ "Blueman-manager",            NULL,      NULL,               0,         1,          -1 },
	{ "satty",                      NULL,      NULL,               0,         1,          -1 },
	{ "Nsxiv",                      "au-wallpaper", NULL,          0,         1,          -1 },
	{ "auseklis-calendar",          NULL,      NULL,               0,         1,          -1 },
	{ "Nm-connection-editor",       NULL,      NULL,               0,         1,          -1 },
	{ NULL,                         "spterm",  NULL,               SPTAG(0),  1,          -1 },
	{ NULL,                         "spbtop",  NULL,               SPTAG(1),  1,          -1 },
};

/* layout(s) */
static float mfact     = 0.50;
static int nmaster     = 1;
static int resizehints = 0;    /* 0: no gaps from terminal size hints */
static const int lockfullscreen = 1;
static const int refreshrate = 120;

#include "fibonacci.c"
static const Layout layouts[] = {
	/* symbol  arrange */
	{ "[\\]",  dwindle },     /* 0 default: Hyprland-style dwindle */
	{ "[]=",   tile },        /* 1 master + stack */
	{ "TTT",   bstack },      /* 2 master on top */
	{ "[M]",   monocle },     /* 3 maximize (keeps bar) */
	{ "><>",   NULL },        /* 4 floating */
	{ "===",   bstackhoriz }, /* 5 */
	{ "[@]",   spiral },      /* 6 */
};

/* key definitions */
#define MODKEY Mod4Mask
#define TAGKEYS(KEY,TAG) \
	{ MODKEY,                       KEY,      view,           {.ui = 1 << TAG} }, \
	{ MODKEY|ShiftMask,             KEY,      tag,            {.ui = 1 << TAG} }, \
	{ MODKEY|Mod1Mask,              KEY,      swapview,       {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask,           KEY,      toggleview,     {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask|ShiftMask, KEY,      toggletag,      {.ui = 1 << TAG} },

#define SH(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }
#define AU(...) { .v = (const char*[]){ "au", __VA_ARGS__, NULL } }

#define STATUSBAR "au-bar"

/* commands */
static char dmenumon[2] = "0";
static const char *dmenucmd[] = { "dmenu_run", "-m", dmenumon, "-fn", dmenufont,
	"-nb", normbg, "-nf", normfg, "-sb", selbg, "-sf", selfg, NULL };
static const char *termcmd[]  = { "ghostty", NULL };

/* movestack: move the focused client up/down the stack (Super+Shift+J/K) */
static void
movestack(const Arg *arg)
{
	Client *c = NULL, *p = NULL, *pc = NULL, *i;

	if (!selmon->sel || selmon->sel->isfloating)
		return;
	if (arg->i > 0) {
		for (c = selmon->sel->next; c && (!ISVISIBLE(c) || c->isfloating); c = c->next);
		if (!c)
			for (c = selmon->clients; c && (!ISVISIBLE(c) || c->isfloating); c = c->next);
	} else {
		for (i = selmon->clients; i != selmon->sel; i = i->next)
			if (ISVISIBLE(i) && !i->isfloating)
				c = i;
		if (!c)
			for (; i; i = i->next)
				if (ISVISIBLE(i) && !i->isfloating)
					c = i;
	}
	for (i = selmon->clients; i && (!p || !pc); i = i->next) {
		if (i->next == selmon->sel)
			p = i;
		if (i->next == c)
			pc = i;
	}
	if (c && c != selmon->sel) {
		Client *temp = selmon->sel->next == c ? selmon->sel : selmon->sel->next;
		selmon->sel->next = c->next == selmon->sel ? c : c->next;
		c->next = temp;
		if (p && p != c)
			p->next = c;
		if (pc && pc != selmon->sel)
			pc->next = selmon->sel;
		if (selmon->sel == selmon->clients)
			selmon->clients = c;
		else if (c == selmon->clients)
			selmon->clients = selmon->sel;
		arrange(selmon);
	}
}

/* shiftview: next/previous tag (Super+Tab / Super+Shift+Tab) */
static void
shiftview(const Arg *arg)
{
	Arg a;
	unsigned int wsmask = (1U << LENGTH(tags)) - 1;
	unsigned int t = selmon->tagset[selmon->seltags] & wsmask;

	if (!t)
		t = 1;
	if (arg->i > 0)
		a.ui = ((t << arg->i) | (t >> (LENGTH(tags) - arg->i))) & wsmask;
	else
		a.ui = ((t >> -arg->i) | (t << (LENGTH(tags) + arg->i))) & wsmask;
	view(&a);
}

/* cyclesplit: Super+S flips dwindle <-> tile (Hyprland togglesplit feel) */
static void
cyclesplit(const Arg *arg)
{
	Arg a = { .v = selmon->lt[selmon->sellt] == &layouts[0] ? &layouts[1] : &layouts[0] };
	setlayout(&a);
}

/* togglemonocle: Super+F toggles maximize (monocle) <-> previous layout */
static void
togglemonocle(const Arg *arg)
{
	if (selmon->lt[selmon->sellt] == &layouts[3])
		setlayout(&(Arg){ .v = NULL });
	else
		setlayout(&(Arg){ .v = &layouts[3] });
}

static void
centerwindow(const Arg *arg)
{
	Client *c = selmon->sel;
	if (!c || c->isfullscreen)
		return;
	if (!c->isfloating && selmon->lt[selmon->sellt]->arrange)
		togglefloating(NULL);
	if (!(c = selmon->sel))
		return;
	resize(c, selmon->wx + (selmon->ww - WIDTH(c)) / 2,
	          selmon->wy + (selmon->wh - HEIGHT(c)) / 2, c->w, c->h, 0);
}

/* Super+Shift+grave: float the window and park it on the scratch tag */
static void
sendtoscratch(const Arg *arg)
{
	Client *c = selmon->sel;
	if (!c)
		return;
	if (!c->isfloating && selmon->lt[selmon->sellt]->arrange)
		togglefloating(NULL);
	tag(arg);
}

#include <X11/XF86keysym.h>

static const Key keys[] = {
	/* modifier                     key        function        argument */
	/* apps (Auseklis bindings) */
	{ MODKEY,                       XK_Return, spawn,          {.v = termcmd } },
	{ MODKEY|Mod1Mask,              XK_Return, spawn,          SH("ghostty -e fish -c 'tmux attach; or tmux new -s work'") },
	{ MODKEY,                       XK_space,  spawn,          AU("launch") },
	{ MODKEY,                       XK_v,      spawn,          AU("clipboard") },
	{ MODKEY|Mod1Mask,              XK_space,  spawn,          SH("auseklis-menu") },
	{ MODKEY|ControlMask,           XK_c,      spawn,          SH("auseklis-menu capture") },
	{ MODKEY|ControlMask,           XK_o,      spawn,          SH("auseklis-menu toggle") },
	{ MODKEY,                       XK_Escape, spawn,          SH("au-power") },
	{ MODKEY,                       XK_slash,  spawn,          SH("auseklis-keys") },
	{ MODKEY,                       XK_o,      spawn,          SH("auseklis-project") },
	{ MODKEY|ShiftMask,             XK_a,      spawn,          SH("auseklis-agents menu") },
	{ MODKEY,                       XK_d,      spawn,          {.v = dmenucmd } },

	/* capture */
	{ MODKEY|ShiftMask,             XK_s,      spawn,          AU("screenshot", "area") },
	{ MODKEY|ShiftMask,             XK_p,      spawn,          AU("screenshot", "monitor-copy") },
	{ 0,                            XK_Print,  spawn,          AU("screenshot", "monitor-save") },
	{ MODKEY|ShiftMask,             XK_c,      spawn,          AU("colorpick") },
	{ MODKEY|Mod1Mask,              XK_r,      spawn,          AU("record") },

	/* windows */
	{ MODKEY,                       XK_q,      killclient,     {0} },
	{ MODKEY,                       XK_w,      killclient,     {0} },
	{ MODKEY,                       XK_f,      togglemonocle,  {0} },
	{ MODKEY|ShiftMask,             XK_f,      togglefullscr,  {0} },
	{ MODKEY,                       XK_t,      togglefloating, {0} },
	{ MODKEY,                       XK_s,      cyclesplit,     {0} },
	{ MODKEY,                       XK_z,      zoom,           {0} },
	{ MODKEY,                       XK_grave,  togglescratch,  {.ui = 0 } },
	{ MODKEY|ShiftMask,             XK_grave,  sendtoscratch,  {.ui = SPTAG(0) } },
	{ MODKEY,                       XK_c,      centerwindow,   {0} },
	{ MODKEY|ControlMask,           XK_t,      spawn,          SH("au-popup btop 120 36 btop") },
	{ MODKEY|ControlMask,           XK_d,      spawn,          SH("au-popup btop 120 36 btop") },

	/* directional focus & move (Hyprland parity: crosses monitors at edges) */
	{ MODKEY,                       XK_h,      focusdir,       {.i = 0 } },
	{ MODKEY,                       XK_j,      focusdir,       {.i = 1 } },
	{ MODKEY,                       XK_k,      focusdir,       {.i = 2 } },
	{ MODKEY,                       XK_l,      focusdir,       {.i = 3 } },
	{ MODKEY,                       XK_Left,   focusdir,       {.i = 0 } },
	{ MODKEY,                       XK_Down,   focusdir,       {.i = 1 } },
	{ MODKEY,                       XK_Up,     focusdir,       {.i = 2 } },
	{ MODKEY,                       XK_Right,  focusdir,       {.i = 3 } },
	{ MODKEY|ShiftMask,             XK_h,      movedir,        {.i = 0 } },
	{ MODKEY|ShiftMask,             XK_j,      movedir,        {.i = 1 } },
	{ MODKEY|ShiftMask,             XK_k,      movedir,        {.i = 2 } },
	{ MODKEY|ShiftMask,             XK_l,      movedir,        {.i = 3 } },
	{ MODKEY|ShiftMask,             XK_Left,   movedir,        {.i = 0 } },
	{ MODKEY|ShiftMask,             XK_Down,   movedir,        {.i = 1 } },
	{ MODKEY|ShiftMask,             XK_Up,     movedir,        {.i = 2 } },
	{ MODKEY|ShiftMask,             XK_Right,  movedir,        {.i = 3 } },
	{ MODKEY,                       XK_bracketleft,  focusmon, {.i = -1 } },
	{ MODKEY,                       XK_bracketright, focusmon, {.i = +1 } },
	{ MODKEY,                       XK_minus,  setmfact,       {.f = -0.05} },
	{ MODKEY,                       XK_equal,  setmfact,       {.f = +0.05} },
	{ MODKEY,                       XK_i,      incnmaster,     {.i = +1 } },
	{ MODKEY|ShiftMask,             XK_i,      incnmaster,     {.i = -1 } },

	/* layouts */
	{ MODKEY|Mod1Mask,              XK_d,      setlayout,      {.v = &layouts[0]} },
	{ MODKEY|Mod1Mask,              XK_t,      setlayout,      {.v = &layouts[1]} },
	{ MODKEY|Mod1Mask,              XK_b,      setlayout,      {.v = &layouts[2]} },
	{ MODKEY|Mod1Mask,              XK_m,      setlayout,      {.v = &layouts[3]} },
	{ MODKEY|Mod1Mask,              XK_f,      setlayout,      {.v = &layouts[4]} },

	/* shared workspaces 1-10 (0 = workspace 10, matching Hyprland) */
	{ MODKEY,                       XK_Tab,    shiftview,      {.i = +1 } },
	{ MODKEY|ShiftMask,             XK_Tab,    shiftview,      {.i = -1 } },
	TAGKEYS(                        XK_1,                      0)
	TAGKEYS(                        XK_2,                      1)
	TAGKEYS(                        XK_3,                      2)
	TAGKEYS(                        XK_4,                      3)
	TAGKEYS(                        XK_5,                      4)
	TAGKEYS(                        XK_6,                      5)
	TAGKEYS(                        XK_7,                      6)
	TAGKEYS(                        XK_8,                      7)
	TAGKEYS(                        XK_9,                      8)
	TAGKEYS(                        XK_0,                      9)

	/* notifications */
	{ MODKEY,                       XK_comma,  spawn,          SH("dunstctl close") },
	{ MODKEY|ShiftMask,             XK_comma,  spawn,          SH("dunstctl close-all") },
	{ MODKEY,                       XK_n,      spawn,          AU("notifications") },

	/* system */
	{ MODKEY|ControlMask,           XK_a,      spawn,          SH("pavucontrol") },
	{ MODKEY|ControlMask,           XK_s,      spawn,          AU("audio-sink") },
	{ MODKEY|ControlMask,           XK_b,      spawn,          SH("blueman-manager") },
	{ MODKEY|ControlMask,           XK_l,      spawn,          AU("lock") },
	{ MODKEY|ControlMask,           XK_n,      spawn,          AU("night") },
	{ MODKEY|ShiftMask,             XK_x,      spawn,          SH("au-power") },
	{ MODKEY|ShiftMask,             XK_w,      spawn,          AU("wallpaper") },
	{ MODKEY|Mod1Mask,              XK_l,      spawn,          SH("$HOME/.local/bin/toggle-dictation.sh") },
	{ MODKEY|Mod1Mask|ShiftMask,    XK_l,      spawn,          SH("$HOME/.local/bin/toggle-dictation-live.sh") },
	{ MODKEY,                       XK_b,      togglebar,      {0} },
	{ MODKEY|ShiftMask,             XK_space,  spawn,          SH("pkill -x au-bar; au-bar &") },
	{ MODKEY,                       XK_F5,     xresreload,     {0} },
	{ MODKEY|ShiftMask,             XK_r,      quit,           {0} },  /* session loop restarts dwm */
	{ MODKEY|ShiftMask,             XK_e,      spawn,          AU("session", "exit") },

	/* media keys */
	{ 0, XF86XK_AudioRaiseVolume,  spawn, AU("osd", "volume", "up") },
	{ 0, XF86XK_AudioLowerVolume,  spawn, AU("osd", "volume", "down") },
	{ 0, XF86XK_AudioMute,         spawn, AU("osd", "volume", "mute") },
	{ 0, XF86XK_AudioMicMute,      spawn, AU("osd", "mic", "mute") },
	{ 0, XF86XK_MonBrightnessUp,   spawn, AU("osd", "brightness", "up") },
	{ 0, XF86XK_MonBrightnessDown, spawn, AU("osd", "brightness", "down") },
	{ 0, XF86XK_AudioPlay,         spawn, SH("playerctl play-pause") },
	{ 0, XF86XK_AudioNext,         spawn, SH("playerctl next") },
	{ 0, XF86XK_AudioPrev,         spawn, SH("playerctl previous") },
};

/* button definitions */
static const Button buttons[] = {
	/* click                event mask      button          function        argument */
	{ ClkLtSymbol,          0,              Button1,        cyclesplit,     {0} },
	{ ClkLtSymbol,          0,              Button3,        setlayout,      {.v = &layouts[3]} },
	{ ClkWinTitle,          0,              Button2,        zoom,           {0} },
	{ ClkStatusText,        0,              Button1,        sigstatusbar,   {.i = 1} },
	{ ClkStatusText,        0,              Button2,        sigstatusbar,   {.i = 2} },
	{ ClkStatusText,        0,              Button3,        sigstatusbar,   {.i = 3} },
	{ ClkStatusText,        0,              Button4,        sigstatusbar,   {.i = 4} },
	{ ClkStatusText,        0,              Button5,        sigstatusbar,   {.i = 5} },
	{ ClkClientWin,         MODKEY,         Button1,        movemouse,      {0} },
	{ ClkClientWin,         MODKEY,         Button2,        togglefloating, {0} },
	{ ClkClientWin,         MODKEY,         Button3,        resizemouse,    {0} },
	{ ClkTagBar,            0,              Button1,        view,           {0} },
	{ ClkTagBar,            0,              Button3,        toggleview,     {0} },
	{ ClkTagBar,            MODKEY,         Button1,        tag,            {0} },
	{ ClkTagBar,            MODKEY,         Button3,        toggletag,      {0} },
};

/* X resources (atlas-theme writes these; Super+F5 reloads) */
static const XResPref resources[] = {
	/* name                type     address */
	{ "dwm.font",          STRING,  &fonts[0] },
	{ "dwm.foreground",    STRING,  &colors[SchemeNorm][ColFg] },
	{ "dwm.background",    STRING,  &colors[SchemeNorm][ColBg] },
	{ "dwm.border",        STRING,  &colors[SchemeNorm][ColBorder] },
	{ "dwm.foregroundSel", STRING,  &colors[SchemeSel][ColFg] },
	{ "dwm.backgroundSel", STRING,  &colors[SchemeSel][ColBg] },
	{ "dwm.borderSel",     STRING,  &colors[SchemeSel][ColBorder] },
	{ "dwm.background",    STRING,  &dmenucmd[6] },
	{ "dwm.foreground",    STRING,  &dmenucmd[8] },
	{ "dwm.backgroundSel", STRING,  &dmenucmd[10] },
	{ "dwm.foregroundSel", STRING,  &dmenucmd[12] },
	{ "dwm.borderpx",      INTEGER, &borderpx },
	{ "dwm.mfact",         FLOAT,   &mfact },
};
