/*
 * Carina, a Home drawn by the GPU: the sky, and glass over it that bends the
 * sky behind it. SDL2 and GLES2 are the TV's own (webOS 5: SDL 2.0.10, soft
 * float ABI), declared here so that no SDK is needed to build it.
 */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned u32; typedef __SIZE_TYPE__ size_t;
#define NULL ((void *)0)
typedef struct FILE FILE;
FILE *fopen(const char *, const char *); int fclose(FILE *); int fprintf(FILE *, const char *, ...); char *fgets(char *, int, FILE *);
int snprintf(char *, size_t, const char *, ...); int fflush(FILE *);
size_t strlen(const char *); char *strchr(const char *, int); char *strrchr(const char *, int); int strcmp(const char *, const char *); int strncmp(const char *, const char *, size_t); void *memmove(void *, const void *, size_t);
char *strdup(const char *); void *memset(void *, int, size_t); void *calloc(size_t, size_t); void *realloc(void *, size_t); void free(void *); char *strstr(const char *, const char *); int atoi(const char *); size_t fread(void *, size_t, size_t, FILE *); size_t fwrite(const void *, size_t, size_t, FILE *);
int chdir(const char *); int access(const char *, int); int close(int);
float expf(float); float sinf(float); float cosf(float); float sqrtf(float); float fabsf(float); double fmod(double, double); double sin(double);
long time(long *); int gettimeofday(long *, void *); struct tm { int sec, min, hour, mday, mon, year, wday, yday, isdst; long off; const char *zone; };
struct tm *localtime(const long *); size_t strftime(char *, size_t, const char *, const struct tm *);
int socket(int, int, int); int connect(int, const void *, u32); int send(int, const void *, size_t, int); int recv(int, void *, size_t, int);
int setsockopt(int, int, int, const void *, u32);

/* SDL */
typedef struct { u32 flags; u32 *format; int w, h, pitch; void *pixels; } Surface;
/* The TV's SDL 2.0.10 has the device a key came from before its state, which SDL's own does not. */
typedef union { u32 type; struct { u32 type, ts, win, which; u8 state, repeat, p2, p3; int scancode, sym; u16 mod; } key;
  struct { u32 type, ts, win; u8 event; } window; struct { u32 type, ts, win, which, state; int x, y; } motion;
  struct { u32 type, ts, win, which; u8 button, state, clicks, p1; int x, y; } button; struct { u32 type, ts, win, which; int x, y; } wheel; u8 pad[128]; } Event;
void *SDL_CreateThread(int (*)(void *), const char *, void *); void *SDL_CreateSemaphore(u32); int SDL_SemWait(void *); int SDL_SemPost(void *); void *SDL_RWFromConstMem(const void *, int); Surface *IMG_Load_RW(void *, int);
int SDL_webOSCursorVisibility(int); int SDL_Init(u32); void SDL_Quit(void); const char *SDL_GetError(void); int SDL_SetHint(const char *, const char *);
void *SDL_CreateWindow(const char *, int, int, int, int, u32); int SDL_GL_SetAttribute(int, int); void *SDL_GL_CreateContext(void *);
void SDL_GL_SwapWindow(void *); int SDL_GL_SetSwapInterval(int); int SDL_PollEvent(Event *); int SDL_WaitEventTimeout(Event *, int); void SDL_Delay(u32);
unsigned long long SDL_GetPerformanceCounter(void); unsigned long long SDL_GetPerformanceFrequency(void);
Surface *SDL_ConvertSurfaceFormat(Surface *, u32, u32); void SDL_FreeSurface(Surface *); void SDL_GetWindowSize(void *, int *, int *);
Surface *IMG_Load(const char *); int TTF_Init(void); void *TTF_OpenFont(const char *, int);
Surface *TTF_RenderUTF8_Blended(void *, const char *, u32); Surface *TTF_RenderUTF8_Blended_Wrapped(void *, const char *, u32, u32);
#define RGBA32 0x16762004u
#define PORT 8674 /* as in service/config.js */

/* GLES2 */
u32 glCreateShader(u32); void glShaderSource(u32, int, const char *const *, const int *); void glCompileShader(u32); void glGetShaderiv(u32, u32, int *);
void glGetShaderInfoLog(u32, int, int *, char *); u32 glCreateProgram(void); void glAttachShader(u32, u32); void glLinkProgram(u32); void glUseProgram(u32);
void glBindAttribLocation(u32, u32, const char *); int glGetUniformLocation(u32, const char *); void glUniform1f(int, float); void glUniform2f(int, float, float);
void glUniform4f(int, float, float, float, float); void glUniform1i(int, int); void glGenTextures(int, u32 *); void glBindTexture(u32, u32); void glActiveTexture(u32);
void glTexParameteri(u32, u32, int); void glTexImage2D(u32, int, int, int, int, int, u32, u32, const void *); void glVertexAttribPointer(u32, int, u32, u8, int, const void *);
void glEnableVertexAttribArray(u32); void glDrawArrays(u32, int, int); void glScissor(int, int, int, int); void glEnable(u32); void glDisable(u32); void glBlendFunc(u32, u32); void glViewport(int, int, int, int);
void glGenBuffers(int, u32 *); void glBindBuffer(u32, u32); void glBufferData(u32, int, const void *, u32); void glClear(u32); void glClearColor(float, float, float, float);
void glGenFramebuffers(int, u32 *); void glBindFramebuffer(u32, u32); void glFramebufferTexture2D(u32, u32, u32, u32, int); u32 glCheckFramebufferStatus(u32);
void glDeleteTextures(int, const u32 *); const u8 *glGetString(u32);

#define SW 1920.f
#define SH 1080.f
#define EDGE 112.f
#define ACTIVE_Y 470.f
#define PX 72.f /* the settings panel, at the left */
#define PW 744.f
enum { APP, INPUT, SHOW };

typedef struct { u32 id; int w, h; } Tex;
typedef struct { char *kind, *id, *title, *sub, *text, *pic; Tex img, label; float x, w, lift, in, off; } Tile; /* off: how far from its place, while others move round it */
typedef struct { int kind, n, col, dock; char *title; Tex head; Tile t[24]; float y, h, scroll, v, to; } Row;
static Row rows[24];
static Row chips; static int chipAt = -1; /* what is plugged in, over the dock's right end; chipAt: the one in focus, or none */
static Row picks; /* what the Source key shows */
/*
 * Left alone for a minute, Home keeps only its sky: this is an OLED, and what stands still wears it.
 * calm: how far all else has faded. Then the galaxy, dimmed, turns faster: spun is its turns so far, haste how much faster.
 */
#define CALM 60
static float calm, haste; static double wall, touched, spun, stillAt;
static int nrows, active, view; /* view: the row the page is at, which the pointer leaves alone */
static float stackY, stackV, deep; static double now; /* double: a float stops counting sixtieths after two days */
static struct { float x, y, w, h, vx, vy, vw, vh; } lens;
static u32 pSky, pGlass, pImg, pDisc, pStar, pBlur;
static Tex sky, clouds, mid, mid2, soft, soft2, way, black, white;
static u32 fSky, fClouds, fMid_, fMid2, fSoft, fSoft2, starBuf, quadBuf;
static FILE *logf;
static void *fHuge, *fBig, *fMid, *fBody, *fSmall, *fTiny, *fTitle;
static int heroRow = -1, heroCol = -1;

static const char *VS = "attribute vec2 a;uniform vec4 r;varying vec2 s;varying vec2 p;varying vec2 t;"
  "void main(){t=a;p=(a-.5)*r.zw;s=r.xy+a*r.zw;gl_Position=vec4(s.x/960.-1.,1.-s.y/540.,0.,1.);}";
/*
 * The sky: the Milky Way from its side, turning like a wheel lying flat. Its
 * core, lean and outline stay where they are; the near side passes one way and
 * the far side, dimmer and behind the dust, the other. sky.jpg is one turn of it
 * unrolled, as the square root of a third of the light. The clouds are drawn at
 * half size, as a CX (webOS 5.6) managed 44 fps with them whole, and the stars
 * over them at full size, to a texture, top row first, which the page shows and all the glass bends.
 */
#define SHADE "float shade(vec2 u){return pow((1.-.50*pow(clamp(1.-u.x/.44,0.,1.),.8))*(1.-.72*pow(clamp((u.y-.52)/.46,0.,1.),1.1)),.725);}"
static const char *VS_DISC = "attribute vec4 a;void main(){gl_Position=vec4(a.xy*2.-1.,0.,1.);}";
static const char *FS_DISC = "precision highp float;uniform sampler2D sky;uniform float turn;" SHADE
  "vec3 at(float f,float v){vec3 c=texture2D(sky,vec2(fract(f*.1591549+turn),.5+v*.00125)).rgb;return c*c*3.;}"
  "void main(){vec2 d=gl_FragCoord.xy*2.-vec2(1293.,423.);float u=d.x*.83867-d.y*.54464,v=d.x*.54464+d.y*.83867;"
  "float s=clamp(u/1120.,-1.,1.),z=sqrt(1.-s*s),f=atan(s,z),w=1./(.36+.64*z),g=exp(-u*u/176400.);"
  "vec3 n=at(f,(v-16.*z)*w),b=at(3.1415927-f,(v+16.*z)*w*1.087);"
  "vec3 c=(n*.78+b*.42*clamp(n.g*3.,.25,1.))*((.24+1.05*g)*z*z)*mix(vec3(.52,.80,1.32),vec3(1.10,.90,.98),clamp((u+830.)/1390.,0.,1.));"
  "c+=exp(-v*v/90000.)*z*vec3(.010,.013,.030)+vec3(.0045,.007,.019);"
  /* Grain of about one step in 255: the dark parts are only some steps deep, and showed as bands that jumped as they moved. */
  "float m=fract(52.9829189*fract(dot(gl_FragCoord.xy,vec2(.06711056,.00583715))))-.5;"
  "gl_FragColor=vec4(pow(1.-exp(-2.*c),vec3(.725))*shade(gl_FragCoord.xy/vec2(960.,540.))+m*.0055,1.);}";
/* A star goes round the same axis: a is where it starts, its height, how far out it is and how bright. */
static const char *VS_STAR = "attribute vec4 a;varying vec4 c;uniform float now,turn;"
  "void main(){float f=a.x+turn*6.2831853,z=cos(f)*a.z,k=1./(1.25-.32*z),u=sin(f)*a.z*1750.*k,v=a.y*k,b=a.w;"
  "vec2 q=vec2(1293.+u*.83867+v*.54464,423.-u*.54464+v*.83867);gl_Position=vec4(q.x/960.-1.,q.y/540.-1.,0.,1.);gl_PointSize=(1.6+4.2*b)*k*1.9;"
  "float w=fract(a.x*71.3+a.y*37.7);b*=(.78+.22*sin(now*(1.1+w*2.)+w*40.))*(.72+.28*z);c=vec4(mix(vec3(.70,.83,1.),vec3(1.,.88,.72),w*w),b);}";
static const char *FS_STAR = "precision highp float;varying vec4 c;" SHADE
  "void main(){vec2 q=gl_PointCoord*2.-1.;float d=dot(q,q);gl_FragColor=vec4(c.rgb*(exp(-d*7.)+.12*max(0.,1.-d))*c.a*shade(gl_FragCoord.xy/vec2(1920.,1080.)),0.);}";
static const char *FS_BLUR = "precision highp float;varying vec2 t;uniform sampler2D sky;uniform vec2 px;"
  "void main(){gl_FragColor=.25*(texture2D(sky,t+px)+texture2D(sky,t-px)+texture2D(sky,t+vec2(px.x,-px.y))+texture2D(sky,t+vec2(-px.x,px.y)));}";
static const char *FS_SKY = "precision highp float;varying vec2 t;uniform sampler2D sky;uniform float dim;"
  /* Grain again, as enlarging the clouds smooths theirs; what is already whole steps rounds back to itself. */
  "void main(){vec3 m=fract(52.9829189*fract(dot(gl_FragCoord.xy,vec2(.06711056,.00583715))+vec3(0.,.37,.71)))-.5;gl_FragColor=vec4(texture2D(sky,t).rgb*dim+m*.0039,1.);}";
static const char *FS_GLASS = "precision highp float;varying vec2 s;varying vec2 p;"
  "uniform sampler2D sky,mid,soft;uniform vec2 hs,light,edge;uniform float dim,veil,R,lit,frost,bend,fade;"
  "vec3 at(sampler2D m,vec2 q){return texture2D(m,q/vec2(1920.,1080.)).rgb;}"
  "void main(){"
  "vec2 q=abs(p)-(hs-R);float d=length(max(q,0.))+min(max(q.x,q.y),0.)-R;"
  /* Outside: the shadow a lifted pane throws. */
  "if(d>.5){float o=exp(-d*d/420.)*.42*lit;gl_FragColor=vec4(0.,0.,0.,o*fade);return;}"
  "vec2 n=(q.x>0.&&q.y>0.?normalize(q):q.x>q.y?vec2(1.,0.):vec2(0.,1.))*sign(p);"
  "float e=-d,w=min(30.,min(hs.x,hs.y)*.62),t=clamp(1.-e/w,0.,1.),b=1.-sqrt(1.-t*t*.98);"
  /* A convex rim: light from further in, each colour by its own amount. */
  "vec2 o=-n*b*bend;"
  /* Stretched along the rim a star would be a streak, so the bent part is read from a softer sky. */
  "vec3 c=at(sky,s);if(t>0.)c=mix(c,vec3(at(mid,s+o*1.2).r,at(mid,s+o).g,at(mid,s+o*.8).b),smoothstep(0.,.18,t));"
  "c=mix(c,at(soft,s+o*.6),frost);"
  "float k=dot(n,light),up=max(k,0.),dn=max(-k,0.);"
  "float line=exp(-(e-1.1)*(e-1.1)/1.1)*(.10+.66*up*up*up+.40*dn*dn*dn);"
  "float glow=exp(-e/9.)*(.03+.07*up+.13*dn*dn)+exp(-e/34.)*.03;"
  "c=c*(dim*(1.10+.55*t)*(1.-.30*exp(-(e-5.)*(e-5.)/9.)));"
  "c+=vec3(.93,.96,1.)*(glow+.022+.10*lit)+line*(1.+.35*lit);c*=veil;"
  "float a=clamp(.5-d,0.,1.)*fade*smoothstep(edge.x,edge.x+50.,s.x)*(1.-smoothstep(edge.y-50.,edge.y,s.x));gl_FragColor=vec4(c*a,a);}";
static const char *FS_IMG = "precision highp float;varying vec2 p;varying vec2 s;varying vec2 t;uniform sampler2D img;uniform vec2 hs,light,edge;uniform vec4 tint;uniform float R;uniform vec4 crop;"
  "void main(){vec4 c=texture2D(img,crop.xy+t*crop.zw)*tint;"
  "if(R>0.){vec2 q=abs(p)-(hs-R);float d=length(max(q,0.))+min(max(q.x,q.y),0.)-R;"
  "vec2 n=(q.x>0.&&q.y>0.?normalize(q):q.x>q.y?vec2(1.,0.):vec2(0.,1.))*sign(p);float k=dot(n,light);"
  "c.rgb+=exp(-(d+1.1)*(d+1.1)/1.2)*(.10+.5*max(k,0.)+.25*max(-k,0.))*c.a;c*=clamp(.5-d,0.,1.);}"
  "gl_FragColor=c*smoothstep(edge.x,edge.x+50.,s.x)*(1.-smoothstep(edge.y-50.,edge.y,s.x));}";

static float lightX, lightY, dim = 1, veil = 1, hidden = 9999, edgeL = -200, edgeR = 2200;

static u32 program(const char *vs, const char *fs) {
  u32 p = glCreateProgram(); const char *src[2]; int i, ok; char msg[600];
  src[0] = vs; src[1] = fs;
  for (i = 0; i < 2; i++) {
    u32 s = glCreateShader(i ? 0x8B30 : 0x8B31);
    glShaderSource(s, 1, &src[i], NULL); glCompileShader(s); glGetShaderiv(s, 0x8B81, &ok);
    if (!ok) { glGetShaderInfoLog(s, sizeof msg, NULL, msg); fprintf(logf, "shader: %s\n", msg); fflush(logf); }
    glAttachShader(p, s);
  }
  glBindAttribLocation(p, 0, "a"); glLinkProgram(p);
  return p;
}
#define U(p, n) glGetUniformLocation(p, n)

static Tex upload(int w, int h, const void *px) {
  Tex t; t.w = w; t.h = h;
  glGenTextures(1, &t.id); glBindTexture(0x0DE1, t.id);
  glTexParameteri(0x0DE1, 0x2801, 0x2601); glTexParameteri(0x0DE1, 0x2800, 0x2601);
  glTexParameteri(0x0DE1, 0x2802, 0x812F); glTexParameteri(0x0DE1, 0x2803, 0x812F);
  glTexImage2D(0x0DE1, 0, 0x1908, w, h, 0, 0x1908, 0x1401, px);
  return t;
}
/* Premultiplied, as the blend expects. SDL packs these rows with no gap. */
static Surface *ready(Surface *in) {
  Surface *s; int i; u8 *b;
  if (!in) return NULL;
  s = SDL_ConvertSurfaceFormat(in, RGBA32, 0); SDL_FreeSurface(in);
  if (!s) return NULL;
  b = s->pixels;
  for (i = 0; i < s->w * s->h; i++, b += 4) if (b[3] != 255) { b[0] = b[0] * b[3] / 255; b[1] = b[1] * b[3] / 255; b[2] = b[2] * b[3] / 255; }
  return s;
}
static Tex fromSurface(Surface *in) {
  Tex none = {0, 0, 0}, t; Surface *s = ready(in);
  if (!s) return none;
  t = upload(s->w, s->h, s->pixels); SDL_FreeSurface(s);
  return t;
}
static Tex text(void *font, const char *s, int wrap) {
  Tex none = {0, 0, 0};
  if (!s || !*s) return none;
  return fromSurface(wrap ? TTF_RenderUTF8_Blended_Wrapped(font, s, 0xffffffff, wrap) : TTF_RenderUTF8_Blended(font, s, 0xffffffff));
}
static void drop(Tex *t) { if (t->id) glDeleteTextures(1, &t->id); t->id = 0; }

/* A texture to draw to, a smaller one of which is the sky blurred. */
static u32 canvas(Tex *t, int w, int h) {
  u32 f; *t = upload(w, h, NULL); glGenFramebuffers(1, &f); glBindFramebuffer(0x8D40, f); glFramebufferTexture2D(0x8D40, 0x8CE0, 0x0DE1, t->id, 0);
  if (glCheckFramebufferStatus(0x8D40) != 0x8CD5) fprintf(logf, "canvas %dx%d failed\n", w, h);
  glBindFramebuffer(0x8D40, 0);
  return f;
}
#define STARS 2600
#define TURN 2400. /* seconds the galaxy takes to turn once, */
#define FAST 480. /* and with nothing else on screen */
static float chance(void) { static u32 x = 2463534242u; x ^= x << 13; x ^= x >> 17; x ^= x << 5; return (x >> 8) / 16777216.f; }
static void loadSky(void) {
  static float star[STARS][4]; static const u8 one[2][4] = {{0, 0, 0, 255}, {255, 255, 255, 255}}; static const float quad[] = {0,0,0,1, 1,0,0,1, 0,1,0,1, 1,1,0,1};
  Surface *s = ready(IMG_Load("sky.jpg")); int i;
  if (s) { way = upload(s->w, s->h, s->pixels); SDL_FreeSurface(s); }
  else fprintf(logf, "sky: %s\n", SDL_GetError());
  black = upload(1, 1, one[0]); white = upload(1, 1, one[1]);
  for (i = 0; i < STARS; i++) {
    float b = chance();
    star[i][0] = chance() * 6.2832f; star[i][1] = (chance() * 2 - 1) * 1700; star[i][2] = .25f + .75f * sqrtf(chance()); star[i][3] = .10f + .90f * b * b * b * b;
  }
  glGenBuffers(1, &starBuf); glBindBuffer(0x8892, starBuf); glBufferData(0x8892, sizeof star, star, 0x88E4);
  glGenBuffers(1, &quadBuf); glBindBuffer(0x8892, quadBuf); glBufferData(0x8892, sizeof quad, quad, 0x88E4); glVertexAttribPointer(0, 4, 0x1406, 0, 0, NULL);
  fSky = canvas(&sky, 1920, 1080); fClouds = canvas(&clouds, 960, 540); fMid_ = canvas(&mid, 480, 270); fMid2 = canvas(&mid2, 480, 270); fSoft = canvas(&soft, 120, 68); fSoft2 = canvas(&soft2, 120, 68);
}
static void space(u32 p, int *L) {
  float f;
  glUseProgram(p);
  if (!L[0]) { L[0] = 1; L[1] = U(p, "turn"); L[2] = U(p, "now"); }
  f = fmod(spun, 1); glUniform1f(L[1], f); glUniform1f(L[2], fmod(now, 3600));
}
static void shrink(u32 to, Tex from, int w, int h, float px) {
  static int L[2];
  glUseProgram(pBlur); if (!L[0]) { L[0] = U(pBlur, "r"); L[1] = U(pBlur, "px"); }
  /* Drawn upside down, as the sky is, so that every texture has its top row first. */
  glBindFramebuffer(0x8D40, to); glViewport(0, 0, w, h); glBindTexture(0x0DE1, from.id); glUniform4f(L[0], 0, SH, SW, -SH); glUniform2f(L[1], px / from.w, px / from.h); glDrawArrays(5, 0, 4);
}
static void drawSky(void) {
  static int disc[4], stars[4], strip = -1;
  glDisable(0x0BE2); glBindFramebuffer(0x8D40, fClouds); glViewport(0, 0, 960, 540);
  /* A quarter of the clouds a frame, once all are there: they turn 0.05 px a frame, and are the dearest thing here.
     Half when they are alone and turn faster. */
  if (strip >= 0) { int h = calm < 1 ? 135 : 270; glEnable(0x0C11); glScissor(0, strip * h % 540, 960, h); }
  strip = (strip + 1) % 4;
  space(pDisc, disc); glBindTexture(0x0DE1, way.id); glDrawArrays(5, 0, 4); glDisable(0x0C11);
  shrink(fSky, clouds, 1920, 1080, 0);
  glEnable(0x0BE2); glBlendFunc(1, 1);
  space(pStar, stars); glBindBuffer(0x8892, starBuf); glVertexAttribPointer(0, 4, 0x1406, 0, 0, NULL); glDrawArrays(0, 0, STARS);
  glBindBuffer(0x8892, quadBuf); glVertexAttribPointer(0, 4, 0x1406, 0, 0, NULL); glDisable(0x0BE2);
  if (calm < .99f) { /* no glass, no need */
  shrink(fMid2, sky, 480, 270, 1); shrink(fMid_, mid2, 480, 270, 1.5f); shrink(fMid2, mid, 480, 270, 2.5f); shrink(fMid_, mid2, 480, 270, 1.5f); shrink(fSoft2, mid, 120, 68, 1); shrink(fSoft, soft2, 120, 68, 1.5f); shrink(fSoft2, soft, 120, 68, 1.5f); shrink(fSoft, soft2, 120, 68, 2.5f); }
  glBindFramebuffer(0x8D40, 0); glViewport(0, 0, 1920, 1080);
}

static void glass(float x, float y, float w, float h, float r, float lit, float frost, float bend, float fade) {
  float m = lit > .01f ? 44 : 1;
  static int L[12], got;
  fade *= 1 - calm; if (fade < .004f) return;
  if (x > SW + m || (x >= hidden && x + w <= PX + PW) || x + w < -m || y > SH + m || y + h < -m) return;
  glUseProgram(pGlass);
  if (!got) { got = 1; L[0] = U(pGlass, "r"); L[1] = U(pGlass, "hs"); L[2] = U(pGlass, "R"); L[3] = U(pGlass, "lit"); L[4] = U(pGlass, "frost"); L[5] = U(pGlass, "bend");
    L[6] = U(pGlass, "fade"); L[8] = U(pGlass, "light"); L[9] = U(pGlass, "dim"); L[10] = U(pGlass, "edge"); L[7] = U(pGlass, "veil"); glUniform1i(U(pGlass, "mid"), 2); glUniform1i(U(pGlass, "sky"), 0); glUniform1i(U(pGlass, "soft"), 1); }
  glActiveTexture(0x84C2); glBindTexture(0x0DE1, mid.id); glActiveTexture(0x84C1); glBindTexture(0x0DE1, soft.id); glActiveTexture(0x84C0); glBindTexture(0x0DE1, sky.id);
  glUniform4f(L[0], x - m, y - m, w + 2 * m, h + 2 * m); glUniform2f(L[1], w / 2, h / 2); glUniform1f(L[2], r); glUniform1f(L[3], lit); glUniform1f(L[4], frost);
  glUniform1f(L[5], bend); glUniform1f(L[6], fade); glUniform2f(L[8], lightX, lightY); glUniform1f(L[9], dim); glUniform1f(L[7], veil); glUniform2f(L[10], edgeL, edgeR);
  glDrawArrays(5, 0, 4);
}
static void image(Tex t, float x, float y, float w, float h, float r, float alpha) {
  static int L[7], got; float want = w / h, have, cw = 1, ch = 1;
  alpha *= 1 - calm;
  if (!t.id || alpha <= .004f || x > SW || (x >= hidden && x + w <= PX + PW) || x + w < 0 || y > SH || y + h < 0) return;
  have = (float)t.w / t.h;
  if (r > 0) { if (have > want) cw = want / have; else ch = have / want; }
  glUseProgram(pImg);
  if (!got) { got = 1; L[0] = U(pImg, "r"); L[1] = U(pImg, "hs"); L[2] = U(pImg, "tint"); L[3] = U(pImg, "R"); L[4] = U(pImg, "crop"); L[5] = U(pImg, "light"); L[6] = U(pImg, "edge"); glUniform1i(U(pImg, "img"), 0); }
  glBindTexture(0x0DE1, t.id);
  glUniform4f(L[0], x, y, w, h); glUniform2f(L[1], w / 2, h / 2); glUniform4f(L[2], alpha * veil, alpha * veil, alpha * veil, alpha); glUniform1f(L[3], r);
  glUniform4f(L[4], (1 - cw) / 2, (1 - ch) / 2, cw, ch); glUniform2f(L[5], lightX, lightY); glUniform2f(L[6], edgeL, edgeR);
  glDrawArrays(5, 0, 4);
}
/* Text at its own size, on whole pixels, where it is sharpest. */
static void label(Tex t, float x, float y, float alpha) { image(t, (int)(x + .5f), (int)(y + .5f), t.w, t.h, 0, alpha); }

/* Critically damped: from any speed, with no overshoot, whatever the frame took. */
static void spring(float *x, float *v, float to, float k, float dt) {
  float e = expf(-k * dt), d = *x - to, c = *v + k * d;
  *x = to + (d + c * dt) * e; *v = (c - k * (d + c * dt)) * e;
}

/*
 * Carina's service on this TV (service/main.js), over plain HTTP. All of it, and the reading
 * of pictures, is off the thread that draws: one thread for the pictures, one
 * for what must not wait behind them.
 */
static char *request(const char *path, const char *body, int *size) {
  struct { u16 family, port; u32 addr; u8 zero[8]; } to = {2, (u16)(PORT >> 8 | (PORT & 255) << 8), 0x0100007F, {0}}; /* 127.0.0.1 */
  long wait[2] = {30, 0}; char head[900], *in = NULL, *p; int s = socket(2, 1, 0), n = 0, room = 0, got;
  if (s < 0) return NULL;
  setsockopt(s, 1, 20, wait, sizeof wait);
  snprintf(head, sizeof head, "%s %s HTTP/1.0\r\nHost: 127.0.0.1:%d\r\nContent-Type: application/json\r\nContent-Length: %d\r\n\r\n%s", body ? "POST" : "GET", path, PORT, body ? (int)strlen(body) : 0, body ? body : "");
  if (!connect(s, &to, sizeof to)) {
    send(s, head, strlen(head), 0x4000);
    do {
      if (room - n < 32769) in = realloc(in, room += 131072);
      got = recv(s, in + n, 32768, 0); if (got > 0) n += got;
    } while (got > 0 && n < 8 << 20);
  }
  close(s);
  if (!in) return NULL;
  in[n] = 0;
  p = n > 12 && !strncmp(in + 9, "200", 3) ? strstr(in, "\r\n\r\n") : NULL;
  if (!p) { free(in); return NULL; }
  p += 4; *size = n - (p - in); memmove(in, p, *size + 1);
  return in;
}
typedef struct { int what, gen, row, tile; char path[256], body[900]; void *out; volatile int state; } Job; /* state 1: asked, 2: answered */
typedef struct { Job job[320]; int put, take; void *sem; } Queue;
enum { SCENE = 1, IMAGE, POST, PAGE, SET };
static Queue pictures, calls, quick; /* quick: what a key asked for, which the scene must not hold up */
static int gen, asking;
static void refresh(void);
static int worker(void *arg) {
  Queue *q = arg; int at = 0, n = 0;
  for (;;) {
    Job *j = &q->job[at++ % 320]; char *d;
    SDL_SemWait(q->sem);
    if (j->what == IMAGE && !strncmp(j->path, "icon:", 5)) { char file[300]; snprintf(file, sizeof file, "icon/%s.png", j->path + 5); j->out = ready(IMG_Load(file)); __sync_synchronize(); j->state = 2; continue; }
    d = j->what == IMAGE && j->gen != gen ? NULL : request(j->path, j->what == POST || j->what == SET ? j->body : NULL, &n);
    if (j->what == IMAGE) { j->out = d ? ready(IMG_Load_RW(SDL_RWFromConstMem(d, n), 1)) : NULL; free(d); }
    else j->out = d;
    __sync_synchronize(); j->state = 2;
  }
  return 0;
}
static Job *ask(Queue *q, int what, const char *path) {
  Job *j = &q->job[q->put % 320];
  if (j->state) return NULL; /* full */
  j->what = what; j->gen = gen; snprintf(j->path, sizeof j->path, "%s", path); q->put++;
  return j;
}
static void go(Queue *q, Job *j) { j->state = 1; __sync_synchronize(); SDL_SemPost(q->sem); }
static void refresh(void) { Job *j; if (!asking && (j = ask(&calls, SCENE, "/scene"))) { asking = 1; go(&calls, j); } }

static Tex weather[4], hour[6][3];
static int hours, clock12, clockShown = -1;
static char words[4][90]; /* how to arrange, and the keyboard's Space, Delete and Done */
static char *head_, *rows_; /* the scene as last drawn, up to its rows and from them */

static int source(Tile *t) { return !strcmp(t->kind, "dev"); }
static void spread(Row *r) {
  int i; Tile *t;
  for (i = 0; i < r->n; i++) {
    t = &r->t[i];
    t->w = !strcmp(t->kind, "settings") ? 148 : r->kind == SHOW ? 194 : 264;
    t->x = i ? r->t[i - 1].x + r->t[i - 1].w + 18 : 0;
  }
}
static int fields(char *line, char **part, int max) {
  int n = 0; while (n < max) { part[n++] = line; if (!(line = strchr(line, '|')) || n == max) break; *line++ = 0; }
  { int i = n; while (i < max) part[i++] = (char *)""; } return n;
}
static void readHead(char *s) {
  char *line, *next, *p[5]; int i, k;
  for (i = 0; i < 4; i++) drop(&weather[i]);
  for (i = 0; i < 6; i++) for (k = 0; k < 3; k++) drop(&hour[i][k]);
  hours = 0; clockShown = -1;
  for (line = s; line && *line; line = next) {
    if ((next = strchr(line, '\n'))) *next++ = 0;
    fields(line, p, 5);
    if (!strcmp(p[0], "clock")) clock12 = atoi(p[1]) == 12;
    else if (!strcmp(p[0], "words")) for (i = 0; i < 4; i++) snprintf(words[i], sizeof words[i], "%s", p[i + 1]);
    else if (!strcmp(p[0], "weather")) { weather[0] = text(fBig, p[1], 0); weather[1] = text(fSmall, p[2], 0); weather[2] = text(fBody, p[3], 0); weather[3] = text(fBody, p[4], 0); }
    else if (!strcmp(p[0], "hour") && hours < 5) { hour[hours][0] = text(fTiny, p[1], 0); hour[hours][1] = text(fSmall, p[2], 0); hour[hours][2] = text(fTiny, p[3], 0); hours++; }
  }
}
/* The first app: Settings is before it. */
static void goHome(void) { chipAt = -1; active = view = 0; rows[0].col = rows[0].n > 1 && !strcmp(rows[0].t[0].kind, "settings"); rows[0].to = 0; }
/* Where the focus was, for when the TV ends the app under another one. In /tmp, so that a restart begins at the top. */
#define PLACE "/tmp/carina.place"
static void keepPlace(void) {
  FILE *f; if (!nrows || !(f = fopen(PLACE, "w"))) return;
  fprintf(f, "%d|%d|%s|%s", active, view, rows[active].t[rows[active].col].kind, rows[active].t[rows[active].col].title); fclose(f);
}
static float centred(Row *r);
static void findPlace(void) {
  char s[500], *p[4]; int n, i, a; FILE *f = fopen(PLACE, "r");
  if (!f) return;
  n = fread(s, 1, sizeof s - 1, f); s[n] = 0; fclose(f); fields(s, p, 4); a = atoi(p[0]);
  if (a < 0 || a >= nrows) return;
  for (i = 0; i < rows[a].n; i++) if (!strcmp(rows[a].t[i].kind, p[2]) && !strcmp(rows[a].t[i].title, p[3])) {
    active = a; view = atoi(p[1]) ? a : 0; rows[a].col = i; rows[a].to = rows[a].scroll = centred(&rows[a]); return;
  }
}
/* A tile that was there before keeps its picture, rather than have it read and uploaded again. */
static void keepPicture(Tile *t, Row *old, int n) {
  int i, k;
  for (i = 0; i < n; i++) for (k = 0; k < old[i].n; k++) {
    Tile *o = &old[i].t[k];
    if (!o->img.id || strcmp(o->id, t->id) || strcmp(o->title, t->title) || strcmp(o->pic, t->pic)) continue;
    t->img = o->img; t->label = o->label; t->in = 1; o->img.id = o->label.id = 0; return;
  }
}
#define CHIP_H 56.f
#define CHIP_Y -96.f /* from the dock's tiles */
/* From the right: they end where the dock does. */
static void spreadChips(void) {
  int i; float x = SW - 72;
  for (i = chips.n - 1; i >= 0; i--) { Tile *t = &chips.t[i]; t->w = 18 + 30 + 12 + t->label.w + 22; x -= t->w; t->x = x; x -= 12; }
}
static struct { int on, at, brief; char want[160]; Tex about; int aboutOf; float in, inV, x, vx, w, vw, still; } picker;
static float pickX, pickW, pickRoom; /* the pill, and the most a name in it takes */
static Tex fit(void *font, const char *s, float max);
static void spreadPicks(void) {
  int i; float x = 14; pickRoom = picks.n ? 1720 / picks.n - 116 : 0; if (pickRoom > 300) pickRoom = 300;
  for (i = 0; i < picks.n; i++) { Tile *t = &picks.t[i]; if (t->label.w > pickRoom) drop(&t->label); if (!t->label.id) t->label = fit(fSmall, t->title, pickRoom); t->w = 26 + 40 + 14 + (t->label.w > pickRoom ? pickRoom : t->label.w) + 30; t->x = x; x += t->w + 6; }
  pickW = x + 8; pickX = (SW - pickW) / 2; picker.aboutOf = -1;
  for (i = 0; *picker.want && i < picks.n; i++) if (!strcmp(picks.t[i].id, picker.want)) { picker.at = i; *picker.want = 0; }
  if (!picker.brief) *picker.want = 0; /* a new source may take a moment to be listed */
  if (picker.at >= picks.n) picker.at = picks.n ? picks.n - 1 : 0;
}
static void dropRow(Row *r) {
  int k; Tile *t;
  free(r->title); drop(&r->head);
  for (k = 0; k < r->n; k++) { t = &r->t[k]; free(t->kind); free(t->id); free(t->title); free(t->sub); free(t->text); free(t->pic); drop(&t->img); drop(&t->label); }
}
static void fill(Tile *t, char **p) { t->kind = strdup(p[1]); t->id = strdup(p[2]); t->title = strdup(p[3]); t->sub = strdup(p[4]); t->text = strdup(p[6]); t->pic = strdup(p[5]); }
static void fetchPicture(Tile *t, int row, int k) { Job *j; if (*t->pic && !t->img.id && (j = ask(&pictures, IMAGE, t->pic))) { j->row = row; j->tile = k; go(&pictures, j); } }
/* A picture that did not come, as with the service still starting, is asked for again, less and less often. */
static double lostAt = -1; static float lostWait = 1.5f;
static void retry(void) {
  int i, k;
  if (lostAt < 0 || now - lostAt < lostWait || pictures.take != pictures.put) return;
  lostAt = -1; if (lostWait < 60) lostWait *= 2;
  for (i = 0; i < nrows; i++) for (k = 0; k < rows[i].n; k++) fetchPicture(&rows[i].t[k], i, k);
  for (k = 0; k < chips.n; k++) fetchPicture(&chips.t[k], -1, k);
  for (k = 0; k < picks.n; k++) fetchPicture(&picks.t[k], -2, k);
}
/* New rows, with the focus left on what it was on. */
static void readRows(char *s) {
  char *line, *next, *p[7], *was = nrows ? strdup(rows[active].title) : NULL, *on = nrows ? strdup(rows[active].t[rows[active].col].title) : NULL;
  Row *r = NULL; Tile *t; int i, k, same = 0, wasActive = active; float y = 0; static Row old[24], oldChips, oldPicks; int nold = nrows; char *chip = chipAt >= 0 ? strdup(chips.t[chipAt].id) : NULL;
  if (!*picker.want && picks.n) snprintf(picker.want, sizeof picker.want, "%s", picks.t[picker.at].id);
  oldPicks = picks; memset(&picks, 0, sizeof picks); oldChips = chips; memset(&chips, 0, sizeof chips); chipAt = -1;
  for (i = 0; i < nold; i++) old[i] = rows[i];
  memset(rows, 0, sizeof rows); nrows = 0; gen++; lostWait = 1.5f;
  for (line = s; line && *line; line = next) {
    if ((next = strchr(line, '\n'))) *next++ = 0;
    fields(line, p, 7);
    if (!strcmp(p[0], "row") && nrows < 24) {
      if (nrows && !rows[nrows - 1].n) { dropRow(&rows[--nrows]); memset(&rows[nrows], 0, sizeof *rows); } /* an empty one has nothing to stand on */
      r = &rows[nrows++]; r->kind = p[1][0] == 'i' ? INPUT : p[1][0] == 's' ? SHOW : APP; r->title = strdup(p[2]); r->dock = nrows == 1; r->head = text(fSmall, p[2], 0);
    } else if (r && !strcmp(p[0], "tile") && r->n < 24) {
      t = &r->t[r->n]; fill(t, p); keepPicture(t, old, nold);
      if (!t->label.id && (source(t) || !*p[5])) t->label = text(fSmall, t->title, 0);
      fetchPicture(t, nrows - 1, r->n++);
    } else if (!strcmp(p[0], "source") && picks.n < 8) {
      t = &picks.t[picks.n]; fill(t, p); keepPicture(t, &oldPicks, 1);
      fetchPicture(t, -2, picks.n++);
    } else if (!strcmp(p[0], "chip") && chips.n < 6) {
      t = &chips.t[chips.n]; fill(t, p); keepPicture(t, &oldChips, 1);
      if (!t->label.id) t->label = text(fTiny, t->text, 0);
      *t->text = 0; /* not a description to show */
      if (chip && !strcmp(chip, t->id)) chipAt = chips.n;
      fetchPicture(t, -1, chips.n++);
    }
  }
  spreadChips(); dropRow(&oldChips); spreadPicks(); dropRow(&oldPicks); free(chip);
  while (nrows && !rows[nrows - 1].n) nrows--;
  active = 0;
  for (i = 0; i < nrows; i++) {
    r = &rows[i]; spread(r); r->h = r->kind == SHOW ? 286 : 148; r->y = y; y += r->h + (r->dock ? 106 : 88);
    if (i < nold && i < 24) { r->scroll = r->to = old[i].to; r->col = old[i].col < 0 ? 0 : old[i].col < r->n ? old[i].col : r->n - 1; }
    if (was && !same && (i == wasActive ? r->dock || !strcmp(r->title, was) : !strcmp(r->title, was))) {
      for (k = 0; k < r->n; k++) if (!strcmp(r->t[k].title, on)) { active = i; r->col = k; same = 1; }
    }
  }
  if (!same && wasActive < nrows) active = wasActive;
  if (!nold && nrows) { goHome(); findPlace(); }
  if (view >= nrows) view = active;
  heroRow = -1;
  for (i = 0; i < nold; i++) dropRow(&old[i]);
  free(was); free(on);
}
static void readScene(const char *d) {
  const char *at = strstr(d, "\nrow|"); char *h, *b;
  if (!at) return;
  h = strdup(d); h[at + 1 - d] = 0;
  if (!head_ || strcmp(h, head_)) { free(head_); head_ = strdup(h); readHead(h); }
  free(h);
  if (!rows_ || strcmp(at + 1, rows_)) { free(rows_); rows_ = strdup(at + 1); b = strdup(at + 1); readRows(b); free(b); }
}
/* A tile being moved, and its new place on the way to the server: a scene from before then is let go. */
static int arranging, settling, again;
/* What the threads have brought; a picture a frame, as each upload takes some of it. */
static void collect(void) {
  Job *j = &calls.job[calls.take % 320]; FILE *f;
  if (j->state == 2) {
    calls.take++;
    if (j->what == SCENE) {
      asking = 0;
      if (arranging || settling) again = 1;
      else if (again) { again = 0; refresh(); }
      else if (j->out) { readScene(j->out); if ((f = fopen("scene.txt", "w"))) { fwrite(j->out, 1, strlen(j->out), f); fclose(f); } }
    }
    free(j->out); j->out = NULL; j->state = 0;
  }
  j = &pictures.job[pictures.take % 320];
  if (j->state == 2) {
    Surface *s = j->out; pictures.take++;
    if (j->gen == gen) {
      Tile *t = j->row == -2 ? &picks.t[j->tile] : j->row < 0 ? &chips.t[j->tile] : &rows[j->row].t[j->tile];
      if (s) t->img = upload(s->w, s->h, s->pixels); else { lostAt = now; if (!t->label.id) t->label = text(fSmall, t->title, 0); }
    }
    if (s) SDL_FreeSurface(s);
    j->out = NULL; j->state = 0;
  }
}

static Tex hero[4], arrow, ways[4]; /* ways: left, up, right, down */
static float heroIn; static double moved;
/* text() cut to a width, at a word. */
static Tex fit(void *font, const char *s, float max) {
  char b[400], *p; Tex t = text(font, s, 0);
  snprintf(b, sizeof b - 4, "%s", s);
  while (t.id && t.w > max && (p = strrchr(b, ' '))) { snprintf(p, 4, "\xE2\x80\xA6"); drop(&t); t = text(font, b, 0); *p = 0; }
  return t;
}
static void showHero(void) {
  Row *r = &rows[active]; Tile *t = chipAt < 0 ? &r->t[r->col] : &chips.t[chipAt]; int i, col = chipAt < 0 ? r->col : -2 - chipAt;
  if (!nrows) return;
  if (heroRow == active && heroCol == col) return;
  if (heroRow >= 0 && now - moved < .11f) return; /* named once the keys pause */
  heroRow = active; heroCol = col; heroIn = 0;
  for (i = 0; i < 4; i++) drop(&hero[i]);
  hero[0] = text(fSmall, r->title, 0); hero[1] = text(fBig, t->title, 0); hero[2] = fit(fMid, t->sub, active || !chips.n ? 1700 : chips.t[0].x - EDGE - 40); hero[3] = text(fBody, t->text, 900);
}

static float centred(Row *r) {
  Tile *l = &r->t[r->n - 1], *t = &r->t[r->col]; float room = SW - 2 * EDGE, max = l->x + l->w - room, x = t->x + t->w / 2 - room / 2;
  return max <= 0 || x < 0 ? 0 : x > max ? max : x;
}
/*
 * Settings, over the page: the server names what each page has, and takes every
 * change (service/panel.js). A choice's options are a page made here.
 */
typedef struct { char type; char *id, *title, *shown, *raw, *desc, *opts; int min, max, off; Tex a, b; } Item;
static struct {
  int open, n, at, depth, loading, wait, held; char *text, *title; Item item[72]; Tex head, about, says; int aboutOf;
  struct { char page[200]; int at; } was[6]; float in, inV, y, yV, scroll, scrollV; double saysAt, setAt; Item *set; const char *owner;
} panel;
static int turn; /* counts pages asked for: an answer to an older one is let go */
static char ownerId[200];
static void quoted(char *to, const char *s);
static void sendSet(void) {
  Item *t = panel.set; Job *j; char id[300], v[300];
  if (!t) return;
  panel.set = NULL;
  if (strlen(t->id) > 140 || strlen(t->raw) > 140 || !(j = ask(&quick, SET, "/settings"))) return;
  quoted(id, t->id); quoted(v, t->raw); j->gen = t->type == 'n' ? -1 : turn; snprintf(j->body, sizeof j->body, "{\"id\":\"%s\",\"value\":\"%s\"}", id, v); go(&quick, j);
}
static void clearPage(void) {
  int i; for (i = 0; i < panel.n; i++) { drop(&panel.item[i].a); drop(&panel.item[i].b); free(panel.item[i].raw); }
  panel.n = 0; panel.aboutOf = -1; free(panel.text); panel.text = NULL; drop(&panel.head);
}
static void askPage(void) {
  char path[240], *to; const char *s = panel.was[panel.depth].page; Job *j;
  to = path + snprintf(path, sizeof path, "/settings?page=");
  for (; *s && to < path + sizeof path - 4; s++) { if (strchr(" %&#+?", *s)) to += snprintf(to, 4, "%%%02X", (u8)*s); else *to++ = *s; }
  *to = 0;
  turn++; if ((j = ask(&quick, PAGE, path))) { j->gen = turn; panel.loading = 1; go(&quick, j); }
}
static void turnTo(const char *page) {
  sendSet(); panel.open = 1; panel.owner = NULL; snprintf(panel.was[panel.depth].page, 200, "%s", page); panel.was[panel.depth].at = 0; panel.at = 0; askPage();
}
static void readPage(char *d) {
  char *line, *next, *p[10]; Item *t = NULL;
  clearPage(); panel.text = d; panel.loading = 0;
  for (line = d; line && *line; line = next) {
    if ((next = strchr(line, '\n'))) *next++ = 0;
    if (!strncmp(line, "opt|", 4)) { if (t && !t->opts) t->opts = line; else if (t) line[-1] = '\n'; continue; } /* its options stay as one text */
    fields(line, p, 10);
    if (!strcmp(p[0], "page")) panel.head = text(fTitle, p[1], 0);
    else if (panel.n < 72 && !strcmp(p[0], "item")) {
      t = &panel.item[panel.n++]; memset(t, 0, sizeof *t);
      t->type = p[1][0]; if (!strcmp(p[1], "choice")) t->type = 'c';
      t->id = p[2]; t->title = p[3]; t->shown = p[4]; t->raw = strdup(p[5]); t->min = atoi(p[6]); t->max = atoi(p[7]); t->off = *p[8]; t->desc = p[9];
    }
  }
  panel.at = panel.was[panel.depth].at; if (panel.at >= panel.n) panel.at = panel.n ? panel.n - 1 : 0;
}
static void say(const char *s) { drop(&panel.says); panel.says = text(fBody, s, 640); panel.saysAt = now; }
static void showOptions(Item *t) {
  char *d, *line, *next, *p[3]; int n = 0, at = 0, len; const char *head = t->title;
  if (!t->opts) return;
  sendSet(); snprintf(ownerId, sizeof ownerId, "%s", t->id);
  d = calloc(strlen(t->opts) * 2 + 4096, 1); len = snprintf(d, 200, "page|%s\n", head);
  for (line = t->opts; line && *line; line = next) {
    char one[256]; if ((next = strchr(line, '\n'))) next++;
    snprintf(one, sizeof one, "%.*s", next ? (int)(next - line - 1) : 250, line); fields(one, p, 3);
    if (!strcmp(p[1], t->raw)) at = n;
    if (n++ < 60) len += snprintf(d + len, 300, "item|vpick|%s|%s||%s||||\n", p[1], p[2], !strcmp(p[1], t->raw) ? "on" : "");
  }
  panel.was[panel.depth].at = panel.at; panel.depth++; panel.was[panel.depth].at = at; turn++; readPage(d); panel.owner = ownerId;
}
/* A keyboard of its own, for a name: four rows of ten and a row of four. */
static const char KEYS[] = "1234567890qwertyuiopasdfghjkl'zxcvbnm-&.";
static struct { int on, at, caps; char s[64], id[200]; Tex shown, key[2][40], word[4]; } typing;
static void typed(void) { drop(&typing.shown); typing.shown = text(fMid, typing.s, 0); }
static void type(Item *t) {
  int i; typing.on = 1; typing.at = 10; typing.caps = 1; snprintf(typing.s, 60, "%s", t->raw); snprintf(typing.id, sizeof typing.id, "%s", t->id); typed();
  for (i = 1; i < 4; i++) { drop(&typing.word[i]); typing.word[i] = text(fSmall, words[i], 0); }
}
static void change(Item *t, const char *raw, const char *shown);
static void typeKey(int code) {
  int n = strlen(typing.s), at = typing.at; Item *t = &panel.item[panel.at];
  if (code == 482 || code == 41) { typing.on = 0; return; }
  if (at < 40) {
    if (code == 79 && at % 10 < 9) at++; else if (code == 80 && at % 10) at--;
    else if (code == 82 && at > 9) at -= 10;
    else if (code == 81) at = at < 30 ? at + 10 : 40 + (at % 10 < 2 ? 0 : at % 10 < 5 ? 1 : at % 10 < 8 ? 2 : 3);
  } else if (code == 79 && at < 43) at++; else if (code == 80 && at > 40) at--; else if (code == 82) at = 30 + (at == 40 ? 0 : at == 41 ? 3 : at == 42 ? 6 : 9);
  typing.at = at;
  if (code != 40 && code != 88) return;
  if (at < 40) { if (n < 40) { typing.s[n] = KEYS[at] - (typing.caps && KEYS[at] >= 'a' && KEYS[at] <= 'z' ? 32 : 0); typing.s[n + 1] = 0; } typing.caps = 0; }
  else if (at == 40) typing.caps = !typing.caps;
  else if (at == 41) { if (n && n < 40) { typing.s[n] = ' '; typing.s[n + 1] = 0; typing.caps = 1; } }
  else if (at == 42) { while (n && (typing.s[--n] & 0xC0) == 0x80) {} typing.s[n] = 0; typing.caps = !n; }
  else { typing.on = 0; if (!strcmp(t->id, typing.id)) { change(t, typing.s, ""); t->shown = t->raw; sendSet(); } return; }
  typed();
}
static void keyBox(int i, float *x, float *y, float *w) {
  static const float at[5] = {0, 134.4f, 336, 537.6f, 672};
  *x = PX + 36 + (i < 40 ? i % 10 * 67.2f : at[i - 40]); *w = i < 40 ? 67.2f : at[i - 39] - at[i - 40]; *y = 330 + (i < 40 ? i / 10 : 4) * 84;
}
static void typeDraw(float slide) {
  int i, up = typing.caps, made = 0; float x, y, w;
  image(white, slide + 50, 296, PW - 100, 2, 0, .35f); label(typing.shown, slide + 52, 240, 1);
  if ((int)(now * 2) & 1) image(white, slide + 56 + typing.shown.w * (typing.shown.id != 0), 242, 2, 38, 0, .9f);
  for (i = 0; i < 44; i++) {
    Tex *k = i < 40 ? &typing.key[up][i] : &typing.word[i - 40]; char one[2] = {0, 0};
    if (!k->id && i <= 40 && made < 8) { made++; one[0] = i == 40 ? 0 : KEYS[i] - (up && KEYS[i] >= 'a' && KEYS[i] <= 'z' ? 32 : 0); *k = text(fMid, i == 40 ? "Aa" : one, 0); }
    keyBox(i, &x, &y, &w); x += slide - PX;
    if (i == typing.at) glass(x + 4, y + 4, w - 8, 76, 20, .9f, .92f, 26, 1);
    if (k->id) label(*k, x + (w - k->w) / 2, y + (84 - k->h) / 2, i == typing.at || (i == 40 && up) ? 1 : .8f);
  }
}
static void back(void) {
  sendSet(); panel.owner = NULL;
  if (!panel.depth) { panel.open = 0; turn++; asking = 0; refresh(); return; }
  panel.depth--; askPage();
}
static void change(Item *t, const char *raw, const char *shown) {
  if (panel.set && panel.set != t) sendSet();
  raw = strdup(raw); free(t->raw); t->raw = (char *)raw; drop(&t->b); t->shown = (char *)shown; panel.set = t; panel.setAt = now;
}
static void act(Item *t) {
  Job *j; char id[300], v[300];
  if (t->off) { say(t->desc); return; }
  if (t->type == 'p') { panel.was[panel.depth].at = panel.at; if (panel.depth < 5) { panel.depth++; turnTo(t->id); } }
  else if (t->type == 't') type(t);
  else if (t->type == 'c') showOptions(t);
  else if (t->type == 's') change(t, strcmp(t->raw, "on") ? "on" : "off", "");
  else if (t->type == 'd') { change(t, "on", t->shown); sendSet(); }
  else if (t->type == 'v' && panel.owner && (j = ask(&quick, SET, "/settings"))) {
    quoted(id, panel.owner); quoted(v, t->id); j->gen = turn; snprintf(j->body, sizeof j->body, "{\"id\":\"%s\",\"value\":\"%s\"}", id, v); go(&quick, j); back();
  }
}
static int repeated; /* the key now handled is one held down */
/* Right opens what has an arrow and Left goes back, but on a slider or a switch, which they set. */
#define OPENS(t) ((t)->type == 'p' || (t)->type == 'c' || (t)->type == 't')
static void panelKey(int code) {
  Item *t = &panel.item[panel.at]; char v[16]; int x;
  if (typing.on) { typeKey(code); return; }
  if (code == 482 || code == 41 || (code == 80 && !repeated && (!panel.n || panel.loading))) { back(); return; }
  if (!panel.n || panel.loading) return;
  if (code == 81 && panel.at < panel.n - 1) panel.at++;
  else if (code == 82 && panel.at) panel.at--;
  else if (code == 40 || code == 88) act(t);
  else if (code == 79 || code == 80) {
    int d = code == 79 ? 1 : -1;
    if (t->type != 'n' && t->type != 's') { if (repeated) return; if (d < 0) back(); else if (OPENS(t)) act(t); return; }
    if (t->off) { say(t->desc); return; }
    if (t->type == 's') change(t, d > 0 ? "on" : "off", "");
    else {
      /* Held, it goes by fives, or a slider of a hundred takes ten seconds. */
      panel.held = now - panel.setAt < .25f ? panel.held + 1 : 0; if (panel.held > 8 && t->max - t->min > 40) d *= 5;
      x = atoi(t->raw) + d; x = x < t->min ? t->min : x > t->max ? t->max : x; snprintf(v, sizeof v, "%d", x); change(t, v, ""); t->shown = t->raw;
    }
  }
}
#define ROW 82.f
#define TOP 188.f
#define BOTTOM 844.f /* eight whole rows */
static int panelPoint(float x, float y) {
  int i = (int)((y - TOP + panel.scroll) / ROW);
  if (x < PX) return 0;
  if (typing.on) { float kx, ky, w; for (i = 0; i < 44; i++) { keyBox(i, &kx, &ky, &w); if (x >= kx && x < kx + w && y >= ky && y < ky + 84) { typing.at = i; return 1; } } return 0; }
  if (x > PX + PW || y < TOP || y > BOTTOM || i < 0 || i >= panel.n) return 0;
  panel.at = i; return 1;
}
static void panelStep(float dt) {
  float to = panel.at * ROW - (BOTTOM - TOP) / 2 + ROW / 2, max = panel.n * ROW - (BOTTOM - TOP); to = to < 0 || max < 0 ? 0 : to > max ? max : to;
  spring(&panel.in, &panel.inV, panel.open, 11, dt); 
  /* Both alike, or the lens leaves its row while the list runs. */
  spring(&panel.y, &panel.yV, panel.at * ROW, 20, dt); spring(&panel.scroll, &panel.scrollV, to, 20, dt);
  if (panel.set && now - panel.setAt > .3f) sendSet();
  if (!panel.open && panel.in < .002f && panel.n) clearPage();
}
static void panelDraw(void) {
  float x = PX - (1 - panel.in) * 860, f = panel.in, y, v; int i, made = 0; Item *t;
  if (f < .004f) return;
  hidden = 9999; veil = .42f; glass(x, 44, PW, 992, 48, .5f, 1, 90, 1); veil = 1;
  label(panel.head, x + 48, 84, 1); if (typing.on) { typeDraw(x); return; } v = panel.loading ? .45f : 1;
  if (panel.n) { y = TOP + panel.y - panel.scroll; y = y < TOP ? TOP : y > BOTTOM - ROW ? BOTTOM - ROW : y; glass(x + 22, y + 3, PW - 44, ROW - 6, 26, .9f, .92f, 30, v); }
  for (i = 0; i < panel.n; i++) {
    float a, ty, rx = x + PW - 50; t = &panel.item[i]; y = TOP + i * ROW - panel.scroll;
    if (y < TOP - ROW || y > BOTTOM) continue;
    a = y < TOP ? 1 - (TOP - y) / 40 : y + ROW > BOTTOM ? 1 - (y + ROW - BOTTOM) / 40 : 1; if (a <= 0) continue;
    a *= v * (t->off ? .5f : 1);
    /* Named as they come into view, a few a frame. */
    if (!t->a.id && made < 3) { t->a = text(fSmall, t->title, 0); made++; }
    if (!t->b.id && made < 3 && *t->shown && t->type != 's') { t->b = text(fBody, t->shown, 0); made++; }
    ty = y + (ROW - t->a.h) / 2; if (t->type == 'n') ty -= 9;
    { float room = t->type == 'c' || t->type == 't' || t->type == 'i' ? 400 : 540, w = t->a.w > room ? room : t->a.w; image(t->a, (int)(x + 50), (int)(ty + (t->a.h - t->a.h * w / (t->a.w ? t->a.w : 1)) / 2), w, t->a.w ? t->a.h * w / t->a.w : 0, 0, a); }
    if (t->type == 's') {
      int on = !strcmp(t->raw, "on"); image(white, rx - 58, y + 25, 58, 32, 16, a * (on ? .92f : .20f));
      image(on ? black : white, rx - (on ? 29 : 55), y + 28, 26, 26, 13, a * .9f);
    } else if (t->type == 'n') {
      float k = t->max > t->min ? (float)(atoi(t->raw) - t->min) / (t->max - t->min) : 0;
      label(t->b, rx - t->b.w, ty, a * .9f); image(white, x + 50, y + 59, PW - 100, 4, 0, a * .16f); image(white, x + 50, y + 59, (PW - 100) * k, 4, 0, a * .92f);
    } else if (t->type == 'v') { if (!strcmp(t->raw, "on")) image(white, rx - 14, y + ROW / 2 - 7, 14, 14, 7, a); }
    else { float w = t->b.w > 224 ? 224 : t->b.w; if (OPENS(t)) { label(arrow, rx - arrow.w, y + (ROW - arrow.h) / 2, a * .6f); rx -= arrow.w + 14; } if (t->b.id) image(t->b, (int)(rx - w), (int)(y + (ROW - t->b.h * w / t->b.w) / 2), w, t->b.h * w / t->b.w, 0, a * .74f); }
  }
  if (panel.n && panel.aboutOf != panel.at && made < 3) { panel.aboutOf = panel.at; drop(&panel.about); panel.about = text(fBody, panel.item[panel.at].desc, 640); }
  image(white, x + 50, 878, PW - 100, 1, 0, .14f);
  if (panel.says.id && now - panel.saysAt < 5) label(panel.says, x + 50, 896, 1); else label(panel.about, x + 50, 896, .72f);
}
static void quick_(void) {
  Job *j = &quick.job[quick.take % 320]; char *d = j->out, *e, *q;
  if (j->state != 2) return;
  quick.take++; j->out = NULL;
  if (j->gen == -2) { settling = 0; free(rows_); rows_ = NULL; /* as the server has it, moved or not */ if (!again) again = asking; refresh(); }
  if (j->what == PAGE && j->gen == turn && panel.open) {
    if (d && !panel.set) { readPage(d); d = NULL; } else { panel.loading = 0; if (!d) say("The TV did not answer"); }
  } else if (j->what != PAGE) {
    if (d && strstr(d, "\"ok\":false")) {
      if ((e = strstr(d, "\"error\":\"")) && (q = strchr(e + 9, '"'))) { *q = 0; say(e + 9); }
      if (panel.open && !panel.owner) { panel.was[panel.depth].at = panel.at; askPage(); }
    } else if (j->what == SET && j->gen == turn && panel.open && !panel.set && !panel.owner) { panel.was[panel.depth].at = panel.at; askPage(); }
  }
  free(d); j->state = 0;
}
static void quoted(char *to, const char *s) { while (*s) { if (*s == '"' || *s == '\\') *to++ = '\\'; *to++ = *s++; } *to = 0; }
static void openTile(Tile *t) {
  char id[300]; Job *j;
  if (!strcmp(t->kind, "settings")) { panel.depth = 0; turnTo("root"); return; }
  if (strlen(t->id) > 140 || !(j = ask(&quick, POST, "/open"))) return;
  quoted(id, t->id); snprintf(j->body, sizeof j->body, "{\"kind\":\"%s\",\"id\":\"%s\"}", t->kind, id); go(&quick, j);
}
static void vertical(int d) {
  Row *r = &rows[active]; float at; int i, best;
  if (active + d < 0 || active + d >= nrows || !rows[active + d].n) return;
  at = r->t[r->col].x + r->t[r->col].w / 2 - r->to;
  active += d; r = &rows[active];
#define OFF(i) fabsf(r->t[i].x + r->t[i].w / 2 - r->to - at)
  for (i = best = 0; i < r->n; i++) if (OFF(i) < OFF(best)) best = i;
  r->col = best;
}
/*
 * Arranging: a tile held down is lifted, the arrows or the pointer carry it,
 * and OK puts it down. In the rows of eight it changes places with another, so they
 * stay eight; between those and the dock it is taken out and put in.
 */
static void settle(Row *r) { int i; float x[24]; for (i = 0; i < r->n; i++) x[i] = r->t[i].x; spread(r); for (i = 0; i < r->n; i++) r->t[i].off += x[i] - r->t[i].x; }
static int first(Row *r) { return r->dock && r->n && !strcmp(r->t[0].kind, "settings"); }
static void swap(Row *a, int i, Row *b, int k) {
  Tile t = a->t[i]; float x = a->t[i].x, y = b->t[k].x;
  a->t[i] = b->t[k]; b->t[k] = t; a->t[i].x = x; b->t[k].x = y;
  if (a == b) { a->t[i].off += y - x; b->t[k].off += x - y; }
}
/* A source goes in its own row or the dock, an app in any row of apps. */
static int holds(int row, Tile *t) { return row >= 0 && row < nrows && (rows[row].dock || rows[row].kind == (source(t) ? INPUT : APP)); }
/* The next row up or down that takes the lifted tile, or -1. */
static int beyond(int d) { Tile *t = &rows[active].t[rows[active].col]; int k = active + d; while (k >= 0 && k < nrows && !holds(k, t)) k += d; return holds(k, t) && (rows[k].n || rows[k].dock) ? k : -1; }
static void carry(int to, int col) {
  Row *a = &rows[active], *b = &rows[to]; Tile t; int i;
  if (!holds(to, &a->t[a->col]) || (to == active && col == a->col)) return;
  if (col < first(b)) col = first(b);
  if (a == b) { int d = col > a->col ? 1 : -1; if (col >= a->n) return; while (a->col != col) { swap(a, a->col, a, a->col + d); a->col += d; } }
  else if (!a->dock && !b->dock) { /* past every tile between, as the server puts it in the order */
    int k = a->col, d = to > active ? 1 : -1;
    if (!b->n) return;
    if (col >= b->n) col = b->n - 1;
    for (i = active; i != to || k != col;) {
      int j = i, m = k + (i == to ? (col > k ? 1 : -1) : d);
      if (m < 0) m = rows[--j].n - 1; else if (m >= rows[i].n) { j++; m = 0; }
      swap(&rows[i], k, &rows[j], m); i = j; k = m;
    }
  }
  else {
    if (b->n >= 24) return;
    if (col > b->n) col = b->n;
    t = a->t[a->col]; for (i = a->col; i < a->n - 1; i++) a->t[i] = a->t[i + 1]; a->n--; memset(&a->t[a->n], 0, sizeof t);
    if (a->col >= a->n) a->col = a->n ? a->n - 1 : 0;
    for (i = b->n; i > col; i--) b->t[i] = b->t[i - 1]; b->n++; b->t[col] = t; b->t[col].off = 0; b->t[col].x = col < b->n - 1 ? b->t[col + 1].x : col ? b->t[col - 1].x + b->t[col - 1].w + 18 : 0;
    settle(a); settle(b); if (a->n) a->to = centred(a);
  }
  active = view = to; b->col = col; b->to = centred(b); heroRow = active; heroCol = col;
}
static void lift(void) {
  Row *r = &rows[active]; Tile *t = &r->t[r->col];
  if (panel.open || !nrows || chipAt >= 0 || r->kind == SHOW || !strcmp(t->kind, "settings") || pictures.take != pictures.put || settling) return;
  arranging = 1; view = active; showHero(); drop(&hero[2]); hero[2] = text(fMid, words[0], 0);
}
static void putDown(void) {
  Row *r = &rows[active]; Job *j; char id[300]; int i, at = r->col - first(r);
  arranging = 0; heroRow = -1;
  for (i = 0; i < active; i++) if (rows[i].kind == r->kind && !rows[i].dock) at += rows[i].n;
  if (strlen(r->t[r->col].id) > 140 || !(j = ask(&quick, SET, "/settings"))) { free(rows_); rows_ = NULL; again = asking; refresh(); return; }
  quoted(id, r->t[r->col].id); j->gen = -2; settling = 1;
  snprintf(j->body, sizeof j->body, "{\"id\":\"move:%s:%s\",\"value\":\"%s:%d\"}", source(&r->t[r->col]) ? "dev" : "app", id, r->dock ? "dock" : "row", at); go(&quick, j);
}
static void carryKey(int code) {
  Row *r = &rows[active]; int i, d = code == 81 ? 1 : -1, best = 0; float at = r->t[r->col].x - r->to;
  if (code == 79) { if (r->col < r->n - 1) carry(active, r->col + 1); else if (!r->dock && active + 1 < nrows) carry(active + 1, 0); }
  else if (code == 80) { if (r->col > first(r)) carry(active, r->col - 1); else if (!r->dock && active && !rows[active - 1].dock) carry(active - 1, rows[active - 1].n - 1); }
  else if (code == 81 || code == 82) {
    if ((d = beyond(d)) < 0) return;
    for (r = &rows[d], i = 0; i < r->n; i++) if (fabsf(r->t[i].x - r->to - at) < fabsf(r->t[best].x - r->to - at)) best = i;
    carry(d, best);
  } else if (code == 40 || code == 88 || code == 482 || code == 41) putDown();
}
/* OK opens a tile as it is let go, as held it lifts it. */
static int holding; static float heldAt;
static void key(int code);
static void pressed(int code) {
  if ((code == 40 || code == 88) && !panel.open && !arranging && !picker.on) { if (!holding) { holding = 1; heldAt = now; } }
  else { holding = 0; key(code); }
}
/* Another app has the keys, so none will come to put a tile down. */
static void letGo(void) { holding = 0; if (arranging) putDown(); }
static void released(void) { if (holding) { holding = 0; key(40); } }
static void chipKey(int code) {
  if (code == 79) { if (chipAt < chips.n - 1) chipAt++; }
  else if (code == 80) { if (chipAt > 0) chipAt--; }
  else if (code == 81) chipAt = -1;
  else if (code == 482 || code == 41) goHome();
  else if (code == 40 || code == 88) openTile(&chips.t[chipAt]);
}
/* The Source key's pill, up from below. brief: for a source just plugged in, which only OK switches to. */
static void openPicker(const char *id) {
  int i; if (panel.open) { sendSet(); panel.open = typing.on = 0; panel.depth = 0; turn++; }
  if (picker.on && !id) { picker.at = picks.n ? (picker.at + 1) % picks.n : 0; picker.still = now; return; }
  letGo(); picker.on = 1; picker.still = now; picker.brief = id != NULL; picker.at = 0; snprintf(picker.want, sizeof picker.want, "%s", id ? id : "");
  for (i = 0; id && i < picks.n; i++) if (!strcmp(picks.t[i].id, id)) { picker.at = i; *picker.want = 0; }
  if (picks.n) { Tile *t = &picks.t[picker.at]; picker.x = t->x; picker.w = t->w; picker.vx = picker.vw = 0; }
  again = asking; refresh();
}
static void pickKey(int code) {
  picker.still = now;
  if (code == 79 || code == 80) *picker.want = 0;
  if (code == 79 && picker.at < picks.n - 1) picker.at++;
  else if (code == 80 && picker.at) picker.at--;
  else if (code == 482 || code == 41) picker.on = 0;
  else if ((code == 40 || code == 88) && picks.n && !*picker.want) { picker.on = 0; openTile(&picks.t[picker.at]); }
}
static void pickStep(float dt) {
  Tile *t = &picks.t[picker.at];
  if (picker.on && now - picker.still > (!picks.n ? 1.5f : picker.brief ? 12 : 8)) picker.on = 0;
  spring(&picker.in, &picker.inV, picker.on, 15, dt);
  spring(&picker.x, &picker.vx, t->x, 24, dt); spring(&picker.w, &picker.vw, t->w, 24, dt);
}
#define PICK_Y 930.f
#define PICK_H 90.f
static void pickDraw(void) {
  float f = picker.in, y = PICK_Y + (1 - f) * 190, sx = fabsf(picker.vx) * .008f, w; int i; Tile *t;
  if (f < .004f || !picks.n) return;
  if (sx > 30) sx = 30;
  glass(pickX, y, pickW, PICK_H, PICK_H / 2, 0, .30f, 70, 1);
  w = picker.w + sx; glass(pickX + picker.x - sx / 2, y + 11 + sx * .06f, w, 68 - sx * .12f, 34 - sx * .06f, 1, 0, 62, 1);
  for (i = 0; i < picks.n; i++) { t = &picks.t[i]; image(t->img, pickX + t->x + 26, y + 25, 40, 40, 0, i == picker.at ? 1 : .8f); { float lw = t->label.w > pickRoom ? pickRoom : t->label.w, lh = t->label.w ? t->label.h * lw / t->label.w : 0; image(t->label, (int)(pickX + t->x + 80), (int)(y + (PICK_H - lh) / 2), lw, lh, 0, i == picker.at ? 1 : .8f); } }
  if (picker.aboutOf != picker.at) { picker.aboutOf = picker.at; drop(&picker.about); picker.about = text(fBody, picks.t[picker.at].sub, 900); }
  label(picker.about, (SW - picker.about.w) / 2, y - 48, .8f * f);
}
/* What the remote's keys and a new source ask for comes through the service, on a thread that waits for it. */
static volatile int onShow = 1, toldAt; static char told[200];
static int listen_(void *arg) {
  (void)arg;
  for (;;) {
    int n; char *d;
    if (!onShow || toldAt) { SDL_Delay(30); continue; }
    d = request("/wait", NULL, &n);
    if (!d) SDL_Delay(1000);
    else if (*d) { snprintf(told, sizeof told, "%s", d); __sync_synchronize(); toldAt = 1; }
    free(d);
  }
  return 0;
}
static void hear(void) {
  if (!toldAt) return;
  touched = now;
  if (!strcmp(told, "sources")) openPicker(NULL);
  else if (!strncmp(told, "new|", 4)) { if (!panel.open) openPicker(told + 4); }
  else if (!strcmp(told, "settings")) { picker.on = 0; if (panel.open) { sendSet(); panel.open = typing.on = 0; panel.depth = 0; turn++; } else { letGo(); panel.depth = 0; turnTo("root"); } }
  __sync_synchronize(); toldAt = 0;
}
static void key(int code) {
  Row *r = &rows[active];
  if (picker.on) { pickKey(code); return; }
  if (panel.open) { panelKey(code); return; }
  if (!nrows) return;
  if (arranging) { carryKey(code); return; }
  moved = now;
  if (chipAt >= 0) { chipKey(code); return; }
  if (code == 82 && !active && chips.n) { /* up from the dock: the nearest */
    int i; float at = EDGE + r->t[r->col].x + r->t[r->col].w / 2 - r->to;
    for (chipAt = 0, i = 1; i < chips.n; i++) if (fabsf(chips.t[i].x + chips.t[i].w / 2 - at) < fabsf(chips.t[chipAt].x + chips.t[chipAt].w / 2 - at)) chipAt = i;
    return;
  }
  if (code == 79) { if (r->col < r->n - 1) r->col++; }
  else if (code == 80) { if (r->col > 0) r->col--; }
  else if (code == 81) vertical(1);
  else if (code == 82) vertical(-1);
  else if (code == 40 || code == 88) { openTile(&r->t[r->col]); return; }
  else if (code == 482 || code == 41) { goHome(); return; } /* Back: to the top, as there is nothing under Home */
  else return;
  view = active; rows[active].to = centred(&rows[active]);
}
/* The Magic Remote's pointer takes the focus, and moves nothing from under itself. */
static int point(float x, float y) {
  int i, k; Row *r; Tile *t; float up;
  if (picker.on) { for (i = 0; i < picks.n; i++) if (y >= PICK_Y && y <= PICK_Y + PICK_H && x >= pickX + picks.t[i].x && x <= pickX + picks.t[i].x + picks.t[i].w) { if (picker.at != i) picker.still = now; picker.at = i; return 1; } return 0; }
  if (panel.open) return panelPoint(x, y);
  up = 748 - stackY + CHIP_Y;
  if (!view && !arranging && y >= up && y <= up + CHIP_H) for (k = 0; k < chips.n; k++) if (x >= chips.t[k].x && x <= chips.t[k].x + chips.t[k].w) { if (chipAt != k) moved = now; chipAt = k; return 1; }
  for (i = 0; i < nrows; i++) {
    r = &rows[i]; up = 748 - stackY + r->y;
    if (i < view || y < up || y > up + r->h) continue;
    for (k = 0; k < r->n; k++) { t = &r->t[k]; if (x >= EDGE + t->x - r->scroll && x <= EDGE + t->x + t->w - r->scroll) { if (arranging) { if (fabsf(rows[active].t[rows[active].col].off) < 30) carry(i, k); return 1; } if (active != i || r->col != k || chipAt >= 0) moved = now; chipAt = -1; active = i; r->col = k; return 1; } }
  }
  return 0;
}

static Tex clock_, date_;
static void drawClock(void) {
  long t = time(NULL); struct tm *m = localtime(&t); char s[64];
  if (m->min != clockShown) {
    clockShown = m->min; drop(&clock_); drop(&date_);
    strftime(s, sizeof s, clock12 ? "%l:%M" : "%H:%M", m); clock_ = text(fHuge, *s == ' ' ? s + 1 : s, 0);
    strftime(s, sizeof s, "%A %e %B", m); date_ = text(fMid, s, 0);
  }
  label(clock_, 108, 44 , 1); label(date_, EDGE, 168, .82f);
}

/* 1 while another window has the keys over this one, such as the input picker: the rows and the title make way for it. */
static int covered; static float away, lifted, owed;
static void pointer(int on);
/* Where the galaxy is, for the screen saver (saver/saver.qml) to go on from: its turns at the clock's zero, and since when. */
static int told_;
static void tellSaver(void) {
  FILE *f = fopen("/tmp/carina.turn", "w"); if (!f) return;
  fprintf(f, "%.6f %.0f\n", fmod(spun, 1) - fmod(wall / FAST, 1), stillAt); fclose(f);
}
/* What stands still in it, the core, dims for as long as nobody is there. */
static float rest(void) { float t = (wall - stillAt) / 600; return .6f - .25f * (t < 0 ? 0 : t > 1 ? 1 : t); }
static void step(float dt) {
  Row *r = &rows[active]; Tile *t = &r->t[r->col]; float to, k; int i, j;
  int still = now - touched > CALM;
  if (still && calm < .01f) pointer(0);
  calm += (still - calm) * (1 - expf((still ? -1.2f : -9) * dt)); if (!still && calm < .004f) calm = 0; if (still && calm > .996f) calm = 1;
  if (still && calm < .5f) stillAt = wall;
  haste += (still - haste) * (1 - expf(-dt / 2.5f)); if (!still && haste < .004f) haste = 0;
  if (!still) told_ = 0; else if (haste > .996f && !told_) { haste = 1; told_ = 1; tellSaver(); }
  panelStep(dt); pickStep(dt);
  if (!nrows) return;
  spring(&stackY, &stackV, view ? 748 + rows[view].y - ACTIVE_Y : 0, 13, dt);
  deep += ((view ? 1 : 0) - deep) * (1 - expf(-9 * dt)); dim = 1 - .62f * deep;
  away += ((covered || (picker.on && picks.n)) - away) * (1 - expf(-12 * dt));
  heroIn += (1 - heroIn) * (1 - expf(-10 * dt));
  for (i = 0; i < nrows; i++) {
    spring(&rows[i].scroll, &rows[i].v, rows[i].to, 15, dt);
    for (j = 0; j < rows[i].n; j++) { to = i == active && j == rows[i].col && chipAt < 0; rows[i].t[j].lift += (to - rows[i].t[j].lift) * (1 - expf(-16 * dt)); rows[i].t[j].off *= expf(-14 * dt); if (rows[i].t[j].img.id) rows[i].t[j].in += (1 - rows[i].t[j].in) * (1 - expf(-7 * dt)); }
  }
  for (j = 0; j < chips.n; j++) { t = &chips.t[j]; t->lift += ((j == chipAt) - t->lift) * (1 - expf(-16 * dt)); if (t->img.id) t->in += (1 - t->in) * (1 - expf(-7 * dt)); }
  if (holding && now - heldAt > .55f) { holding = 0; lift(); }
  lifted += (arranging - lifted) * (1 - expf(-12 * dt));
  /* The lens: one drop of glass that runs to the tile in focus, drawn out along the way it moves. */
  if (chipAt >= 0) {
    t = &chips.t[chipAt]; k = 21;
    spring(&lens.x, &lens.vx, t->x + t->w / 2, k, dt); spring(&lens.y, &lens.vy, CHIP_Y + CHIP_H / 2, k, dt);
    spring(&lens.w, &lens.vw, t->w + 12, k, dt); spring(&lens.h, &lens.vh, CHIP_H + 12, k, dt);
    return;
  }
  t = &r->t[r->col]; k = 21; to = 9 + lifted * (6 + 2.5f * sinf(now * 5));
  spring(&lens.x, &lens.vx, EDGE + t->x + t->w / 2 - r->to, k, dt); spring(&lens.y, &lens.vy, r->y + r->h / 2, k, dt);
  spring(&lens.w, &lens.vw, t->w + 2 * to, k, dt); spring(&lens.h, &lens.vh, r->h + 2 * to, k, dt);
}

/* An arrow on each side of a lifted tile, faint where it cannot go. */
static void drawWays(float top) {
  if (lifted < .02f || chipAt >= 0) return;
  Row *r = &rows[active]; int i, last = r->col >= r->n - 1; float out = 8 + 5 * sinf(now * 5), f = lifted * (1 - away);
#define FLAT(k) ((k) >= 0 && (k) < nrows && rows[k].kind == r->kind && !rows[k].dock && !r->dock)
  int can[4] = {r->col > first(r) || FLAT(active - 1), beyond(-1) >= 0, !last || FLAT(active + 1), beyond(1) >= 0};
  for (i = 0; i < 4; i++) {
    float d = can[i] ? out : 8, x = lens.x + (i == 0 ? -lens.w / 2 - d : i == 2 ? lens.w / 2 + d : 0), y = top + lens.y + (i == 1 ? -lens.h / 2 - d : i == 3 ? lens.h / 2 + d : 0), a = f * (can[i] ? 1 : .35f);
    glass(x - 24, y - 24, 48, 48, 24, .9f, .95f, 18, a); label(ways[i], x - ways[i].w / 2.f, y - ways[i].h / 2.f, a);
  }
}
static void drawLens(float top, float rad) {
  float sx = fabsf(lens.vx) * .010f, sy = fabsf(lens.vy) * .010f, w, h;
  if (sx > 46) sx = 46; if (sy > 30) sy = 30;
  w = lens.w + sx - sy * .4f; h = lens.h + sy - sx * .28f; if (rad > h / 2) rad = h / 2;
  glass(lens.x - w / 2, top + lens.y - h / 2, w, h, rad, 1, 0, 62, 1 - away);
}
static void drawChips(float top) {
  float f = (1 - away) * (1 - deep), y = top + CHIP_Y; int i; Tile *t;
  if (f > .01f) for (i = 0; i < chips.n; i++) { t = &chips.t[i]; glass(t->x, y, t->w, CHIP_H, CHIP_H / 2, 0, .10f, 26, f * (1 - t->lift)); }
  if (chipAt >= 0) drawLens(top, CHIP_H / 2 + 6);
  if (f > .01f) for (i = 0; i < chips.n; i++) { t = &chips.t[i]; image(t->img, t->x + 18, y + 13, 30, 30, 0, f * t->in); label(t->label, t->x + 60, y + (CHIP_H - t->label.h) / 2, .92f * f); }
}
static void draw(void) {
  int i, j; Row *r; Tile *t; float top = 748 - stackY, up, x, y, w, h, s, f;
  /* The light swings slowly. It lights every pane, so it takes nothing from the lens: a long jump of that lit the whole page. */
  x = -.62f + .22f * sinf(now * .31f); y = -.78f + .1f * cosf(now * .23f); s = sqrtf(x * x + y * y); lightX = x / s; lightY = y / s;
  drawSky(); veil = 1 - .5f * panel.in; hidden = panel.in > .97f ? PX : 9999; /* what the panel is all over need not be drawn */
  glUseProgram(pSky);
  { static int L[2]; if (!L[0]) { L[0] = U(pSky, "r"); L[1] = U(pSky, "dim"); }
    glBindTexture(0x0DE1, sky.id); glUniform4f(L[0], 0, 0, SW, SH); glUniform1f(L[1], (dim * veil + (rest() - dim * veil) * calm)); glDrawArrays(5, 0, 4); }
  glEnable(0x0BE2); glBlendFunc(1, 0x0303);
  for (i = 0; i < nrows; i++) {
    r = &rows[i]; up = top + r->y;
    f = (up - 330) / 110; f = (f < 0 ? 0 : f > 1 ? 1 : f) * (1 - away); /* rows gone by fade under the title */
    if (up > SH + 60 || f < .01f) continue;
    if (r->dock) glass(72, up - 26, SW - 144, r->h + 52, 50, 0, .10f, 78, f);
    else label(r->head, EDGE, up - 46, .92f * f * (i == view ? 1 - deep : 1)); /* the title above names the row the page is at */
    if (r->dock) { edgeL = 74; edgeR = 1846; }
    for (j = 0; j < r->n; j++) {
      t = &r->t[j]; x = EDGE + t->x + t->off - r->scroll;
      if (x > SW || x + t->w < 0) continue;
      if (r->kind != SHOW || t->in < .95f) glass(x, up, t->w, r->h, 30, 0, .06f, 46, f * (1 - t->lift));
    }
    if (i == active && chipAt < 0) drawLens(top, r->kind == SHOW ? 31 : 38);
    for (j = 0; j < r->n; j++) {
      t = &r->t[j]; x = EDGE + t->x + t->off - r->scroll; if (x > SW || x + t->w < 0) continue;
      s = 1 + (.035f + .03f * lifted) * t->lift; w = t->w * s; h = r->h * s; x -= (w - t->w) / 2; y = up - (h - r->h) / 2;
      if (r->kind == SHOW) image(t->img, x, y, w, h, 24, f * t->in);
      else if (source(t)) {
        float lw = t->label.w > w - 32 ? w - 32 : t->label.w, lh = t->label.w ? t->label.h * lw / t->label.w : 0;
        image(t->img, x + w / 2 - 30 * s, y + 24 * s, 60 * s, 60 * s, 0, f * t->in); image(t->label, x + (w - lw) / 2, y + 98 * s, lw, lh, 0, .92f * f);
      } else if (!strcmp(t->kind, "settings")) image(t->img, x + w / 2 - 32 * s, y + h / 2 - 32 * s, 64 * s, 64 * s, 0, f * t->in);
      else {
        if (t->img.id) { float iw = t->img.w > 400 ? w : 100 * s, ih = t->img.w > 400 ? h : 100 * s; image(t->img, x + (w - iw) / 2, y + (h - ih) / 2, iw, ih, t->img.w > 400 ? 0 : 22 * s, f * t->in); }
        else { float lw = t->label.w > w - 32 ? w - 32 : t->label.w, lh = t->label.w ? t->label.h * lw / t->label.w : 0; image(t->label, x + (w - lw) / 2, y + (h - lh) / 2, lw, lh, 0, f); }
      }
    }
    edgeL = -200; edgeR = 2200;
  }
  if (nrows) { drawChips(top); drawWays(top); }
  drawClock();
  x = 1310; y = 48; f = (1 - deep) * (1 - away);
  if (f > .01f && weather[0].id) {
    glass(x, y, 538, hours ? 300 : 200, 40, 0, .42f, 70, f);
    label(weather[0], x + 34, y + 22, f); label(weather[1], x + 56 + weather[0].w, y + 38, f); label(weather[2], x + 56 + weather[0].w, y + 74, .8f * f); label(weather[3], x + 34, y + 134, .8f * f);
    for (i = 0; i < hours; i++) for (j = 0; j < 3; j++) label(hour[i][j], x + 74 + i * 97.5f - hour[i][j].w / 2, y + 190 + j * 30, (j == 1 ? 1 : .68f) * f);
  }
  y = (hero[2].id ? 500 : 562) - 268 * deep; /* a name alone sits down on its row */ s = 14 * (1 - heroIn);
  f = heroIn * (1 - away);
  label(hero[0], EDGE, y - 0, .75f * f); label(hero[1], EDGE - 4, y + 28 + s, f); label(hero[2], EDGE, y + 138 + s, .85f * f);
  label(hero[3], 960, 246, .72f * f * deep);
  pickDraw(); panelDraw();
}

/* With a file named "bench" beside it, it presses its own keys and writes how long each frame took. */
static int benching; static float ms[4000]; static int nms;
static void report(const char *what) {
  int i, j, late = 0; float sum = 0, x;
  for (i = 1; i < nms; i++) { x = ms[i]; for (j = i; j > 0 && ms[j - 1] > x; j--) ms[j] = ms[j - 1]; ms[j] = x; }
  for (i = 0; i < nms; i++) { sum += ms[i]; late += ms[i] > 20; }
  if (nms) fprintf(logf, "%s: fps %.1f p50 %.1f p95 %.1f p99 %.1f max %.1f late %d/%d\n", what, nms * 1000 / sum, ms[nms / 2], ms[nms * 95 / 100], ms[nms * 99 / 100], ms[nms - 1], late, nms);
  fflush(logf); nms = 0;
}
static void bench(void) {
  if (benching == 2) { if (calm == 1) { report("fading"); benching = 3; } return; }
  if (benching == 3) { if (nms > 600) { report("calm"); benching = 0; fprintf(logf, "done\n"); fflush(logf); } return; }
  static const u8 keys[] = {79,79,79,79,79,80,80,80,80,80, 81,81,81,81,81,82,82,82,82,82, 80,40,81,81,81,81,82,82,40,81,81,81,81,81,81,81}; static int at = -1; static float next = 3; 
  if (!nrows || pictures.take != pictures.put) { next = now + 2; nms = 0; return; }
  if (now < next) return;
  if (at < 0) report("idle"); else if (at == 10) report("across"); else if (at == 20) report("down"); else if (at == 36) { report("settings"); benching = 2; touched = now - CALM - 1; return; }
  if (at < 0 || at == 20) { active = view = rows[0].col = 0; rows[0].to = 0; chipAt = -1; } /* on Settings, or OK would open an app */
  at = at < 0 ? 0 : at; key(keys[at++]); next = now + (at == 22 || at == 29 ? 2.5f : .3f);
}

/* A press on the remote puts the pointer away. It comes back once moved further than a hand holding the remote shakes. */
static int pointing = 1; static float restX = -1, restY;
/* Hidden again on each press: the TV shows it by itself as another window comes or goes, and does not say so. */
static void pointer(int on) { if (!on || !pointing) SDL_webOSCursorVisibility(on); pointing = on; restX = -1; }
static int aimed(int x, int y) {
  if (pointing) return 1;
  if (restX < 0) { restX = x; restY = y; }
  if (fabsf(x - restX) + fabsf(y - restY) < 60) return 0;
  pointer(1); return 1;
}

/* 1 where it only brings Home back: nobody aims at what they can't see. */
static int woke(void) { int was = now - touched > CALM && calm > .3f; touched = now; return was; }

int main(int argc, char **argv) {
  void *win; Event e; int run = 1, shown = 1, w = 0, h = 0; double last, f, begun, asked = 0;
  char dir[256], *p; FILE *wf;
  snprintf(dir, sizeof dir, "%s", argv[0]); if ((p = strrchr(dir, '/'))) { *p = 0; chdir(dir); }
  logf = fopen("home.log", "w"); if (!logf) logf = fopen("/tmp/carina.log", "w"); if (!logf) logf = fopen("/dev/null", "w");
  (void)argc;
  SDL_SetHint("SDL_WEBOS_ACCESS_POLICY_KEYS_BACK", "true");
  if (SDL_Init(0x20)) { fprintf(logf, "init: %s\n", SDL_GetError()); fclose(logf); return 1; }
  SDL_GL_SetAttribute(21, 4); SDL_GL_SetAttribute(17, 2); SDL_GL_SetAttribute(5, 1); SDL_GL_SetAttribute(3, 0); /* ES 2, double buffered, opaque */
  win = SDL_CreateWindow("Carina", 0, 0, 1920, 1080, 0x1003);
  if (!win || !SDL_GL_CreateContext(win)) { fprintf(logf, "window: %s\n", SDL_GetError()); fclose(logf); return 1; }
  SDL_GL_SetSwapInterval(1); SDL_GetWindowSize(win, &w, &h);
  fprintf(logf, "%s, %dx%d\n", glGetString(0x1F01), w, h); fflush(logf);
  TTF_Init(); fHuge = TTF_OpenFont("Outfit-Light.ttf", 110); fBig = TTF_OpenFont("Outfit-Regular.ttf", 84); fMid = TTF_OpenFont("Manrope-Regular.ttf", 28);
  fBody = TTF_OpenFont("Manrope-Regular.ttf", 24); fSmall = TTF_OpenFont("Manrope-SemiBold.ttf", 24); fTiny = TTF_OpenFont("Manrope-Regular.ttf", 20); fTitle = TTF_OpenFont("Outfit-Regular.ttf", 54);
  pSky = program(VS, FS_SKY); pGlass = program(VS, FS_GLASS); pImg = program(VS, FS_IMG); pDisc = program(VS_DISC, FS_DISC); pStar = program(VS_STAR, FS_STAR); pBlur = program(VS, FS_BLUR);
  glEnableVertexAttribArray(0); loadSky(); arrow = text(fMid, "\xE2\x80\xBA", 0);
  { static const char *const to[4] = {"\xE2\x86\x90", "\xE2\x86\x91", "\xE2\x86\x92", "\xE2\x86\x93"}; for (w = 0; w < 4; w++) ways[w] = text(fSmall, to[w], 0); }
  pictures.sem = SDL_CreateSemaphore(0); calls.sem = SDL_CreateSemaphore(0); quick.sem = SDL_CreateSemaphore(0); SDL_CreateThread(worker, "quick", &quick); SDL_CreateThread(worker, "pictures", &pictures); SDL_CreateThread(worker, "calls", &calls); SDL_CreateThread(listen_, "listen", NULL);
  /* The last scene at once, then the server's. */
  if ((wf = fopen("scene.txt", "r"))) { static char was[65536]; was[fread(was, 1, sizeof was - 1, wf)] = 0; fclose(wf); readScene(was); }
  refresh();
  benching = !access("bench", 0);
  lens.x = EDGE + 132; lens.y = 74; lens.w = 282; lens.h = 166;
  f = (double)SDL_GetPerformanceFrequency(); last = SDL_GetPerformanceCounter() / f; { long tv[2] = {0, 0}; gettimeofday(tv, NULL); begun = tv[0] + tv[1] / 1e6 - last; }
  while (run) {
    double t; float dt;
    while (shown ? SDL_PollEvent(&e) : SDL_WaitEventTimeout(&e, 1000)) {
      if (e.type == 0x100) run = 0;
      else if (e.type == 0x103 || e.type == 0x104) { shown = 0; letGo(); keepPlace(); panel.open = typing.on = picker.on = 0; }
      else if (e.type == 0x105 || e.type == 0x106) { shown = 1; touched = now; last = SDL_GetPerformanceCounter() / f; asked = 0; }
      else if (e.type == 0x200 && (e.window.event == 2 || e.window.event == 7)) { shown = 0; letGo(); keepPlace(); picker.on = 0; }   /* hidden, minimised */
      else if (e.type == 0x200 && e.window.event == 13) { covered = 1; letGo(); keepPlace(); } /* the keys went elsewhere */
      else if (e.type == 0x200 && (e.window.event == 1 || e.window.event == 9 || e.window.event == 12)) { shown = 1; covered = 0; touched = now; pointer(0); last = SDL_GetPerformanceCounter() / f; asked = 0; }
      else if (e.type == 0x300) { if (!e.key.repeat && e.key.scancode > 0) { fprintf(logf, "key %d\n", e.key.scancode); fflush(logf); } pointer(0); repeated = e.key.repeat; if (woke()) continue; if (!e.key.repeat || (e.key.scancode != 40 && e.key.scancode != 88)) pressed(e.key.scancode); }
      else if (e.type == 0x301) { if (e.key.scancode == 40 || e.key.scancode == 88) released(); }
      else if (e.type == 0x400) { if (aimed(e.motion.x, e.motion.y) && !woke()) point(e.motion.x, e.motion.y); }
      else if (e.type == 0x401) { pointer(1); if (!woke() && e.button.button == 1 && point(e.button.x, e.button.y)) pressed(40); }
      else if (e.type == 0x402) { if (e.button.button == 1) released(); }
      else if (e.type == 0x403 && e.wheel.y && !woke()) key(e.wheel.y < 0 ? 81 : 82);
    }
    onShow = shown;
    if (!shown) { toldAt = 0; continue; } /* or it would open on the way back */
    t = SDL_GetPerformanceCounter() / f; dt = (float)(t - last); last = t; { double was = wall; wall = begun + t; if (was) spun += (wall - was) * (1 / TURN + (1 / FAST - 1 / TURN) * haste); }
    if (t - asked > 20 || (!nrows && t - asked > 3)) { asked = t; refresh(); }
    collect(); retry(); quick_(); hear();
    if (benching && nms < 4000 && now > 1) ms[nms++] = dt * 1000;
    if (dt > .05f) dt = .05f;
    /* The compositor lets go of a frame some ms early or late while it still shows for a sixtieth: motion goes by whole sixtieths. */
    owed += dt; { int n = owed * 60 + .25f; if (n < 1) n = 1; dt = n / 60.f; owed -= dt; if (owed < -.02f) owed = -.02f; }
    now += dt;
    if (benching) bench();
    step(dt); showHero(); draw();
    SDL_GL_SwapWindow(win);
  }
  SDL_Quit(); fclose(logf);
  return 0;
}
