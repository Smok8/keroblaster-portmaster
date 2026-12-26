/* Shim x86_64 Kero Blaster.
   - Simbolos SDL2 que el SDL envuelto de box64/Knulli no expone.
   - dlclose ignorado (v1.8): filtrar backend audio es seguro.
   - v2.1: ventana forzada al panel, blit final encajado sin recorte.
   Diagnostico v1.9: ruta de salida del juego (exit/_exit/abort/SDL_Quit),
     eventos SDL (QUIT?), frames presentados, fopen/open fallidos fuera de
     rutas del sistema, pthread_create. Una sola pasada: saber si el juego
     sale solo, recibe QUIT, o cae, y que archivo le falta si es eso. */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <time.h>
#include <errno.h>
#include <fcntl.h>
#include <dlfcn.h>
#include <unistd.h>
#include <sys/syscall.h>

typedef struct { int x,y,w,h; } Rect;
typedef struct { float x,y,w,h; } FRect;
static void klog(const char *fmt, ...);
static int env_int(const char*n,int d){ const char*e=getenv(n); if(!e) return d; int v=0; while(*e>='0'&&*e<='9'){v=v*10+(*e-'0');e++;} return v>0?v:d; }
static int panel_w(void){ return env_int("KERO_PANEL_W",640); }
static int panel_h(void){ return env_int("KERO_PANEL_H",480); }
static int rnd(float f){ return (int)(f>=0?f+0.5f:f-0.5f); }
/* v2.1: el blit final del juego en scaling_mode!=1 es 720x480 en x=-40
   sobre panel 640x480 (fill 3:2, recorta lados: lo que se vio en hardware).
   Si un destino grande se sale del panel, encajar entero preservando
   aspecto y centrado: 720x480 -> 640x427 en (0,26). Sin recorte. */
static Rect fit_panel(Rect d){
  int pw=panel_w(), ph=panel_h();
  if(d.w>=400 && d.h>=300 && (d.x<0||d.y<0||d.x+d.w>pw||d.y+d.h>ph)){
    float sc=(float)pw/d.w; float sy=(float)ph/d.h; if(sy<sc) sc=sy;
    Rect o; o.w=rnd(d.w*sc); o.h=rnd(d.h*sc);
    o.x=(pw-o.w)/2; o.y=(ph-o.h)/2;
    static int logged; if(!logged){ logged=1;
      klog("blit final %dx%d en (%d,%d) se salia del panel %dx%d -> encajado %dx%d en (%d,%d) sin recorte",
           d.w,d.h,d.x,d.y,pw,ph,o.w,o.h,o.x,o.y); }
    return o;
  }
  return d;
}
extern int SDL_RenderCopy(void*,void*,const Rect*,const Rect*);
int SDL_RenderCopyF(void*r,void*t,const Rect*s,const FRect*d){
  if(!d) return SDL_RenderCopy(r,t,s,0);
  Rect dd=fit_panel((Rect){rnd(d->x),rnd(d->y),rnd(d->w),rnd(d->h)});
  return SDL_RenderCopy(r,t,s,&dd);
}
int SDL_SetTextureScaleMode(void*t,int m){(void)t;(void)m;return 0;}
int SDL_GetDisplayUsableBounds(int i,Rect*b){
  (void)i; if(b){ b->x=0;b->y=0;b->w=panel_w();b->h=panel_h(); } return 0;
}
int SDL_GetDisplayBounds(int i,Rect*b){ return SDL_GetDisplayUsableBounds(i,b); }
int SDL_OpenURL(const char*u){(void)u;return -1;}
/* Ventana siempre al panel: nada de fullscreen-desktop de crusty que
   descentra/recorta. El juego pide 480x320 y centra en (80,80). */
void *SDL_CreateWindow(const char*title,int x,int y,int w,int h,unsigned flags){
  void*(*real)(const char*,int,int,int,int,unsigned)=dlsym(RTLD_NEXT,"SDL_CreateWindow");
  klog("SDL_CreateWindow pedido %dx%d pos=%d,%d flags=0x%x -> forzado panel %dx%d pos=0,0 sin fullscreen",
       w,h,x,y,flags,panel_w(),panel_h());
  if(!real) return 0;
  return real(title,0,0,panel_w(),panel_h(),flags & ~0x1001u);
}
void SDL_SetWindowSize(void*win,int w,int h){
  void(*real)(void*,int,int)=dlsym(RTLD_NEXT,"SDL_SetWindowSize");
  static int logged; if(!logged){logged=1;klog("SDL_SetWindowSize pedido %dx%d -> panel %dx%d",w,h,panel_w(),panel_h());}
  if(real) real(win,panel_w(),panel_h());
}
void SDL_SetWindowPosition(void*win,int x,int y){
  void(*real)(void*,int,int)=dlsym(RTLD_NEXT,"SDL_SetWindowPosition");
  static int logged; if(!logged){logged=1;klog("SDL_SetWindowPosition pedido %d,%d -> 0,0",x,y);}
  if(real) real(win,0,0);
}
int SDL_SetWindowFullscreen(void*win,unsigned flags){
  (void)win; klog("SDL_SetWindowFullscreen flags=0x%x ignorado (ventana ya al panel)",flags); return 0;
}
void SDL_GetWindowSize(void*win,int*w,int*h){
  void(*real)(void*,int*,int*)=dlsym(RTLD_NEXT,"SDL_GetWindowSize");
  if(real) real(win,w,h);
  if(w) *w=panel_w(); if(h) *h=panel_h();
}
int SDL_GetDesktopDisplayMode(int idx,void*mode){
  int(*real)(int,void*)=dlsym(RTLD_NEXT,"SDL_GetDesktopDisplayMode");
  int r=real?real(idx,mode):-1;
  if(mode){ int*m=(int*)mode; m[1]=panel_w(); m[2]=panel_h(); }
  return r==0?0:0;
}
int SDL_RenderSetLogicalSize(void*r,int w,int h){
  int(*real)(void*,int,int)=dlsym(RTLD_NEXT,"SDL_RenderSetLogicalSize");
  klog("SDL_RenderSetLogicalSize %dx%d",w,h);
  return real?real(r,w,h):0;
}

static long long t0ms;
static long long nowms(void) {
    struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
    long long ms = (long long)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
    if (!t0ms) t0ms = ms;
    return ms - t0ms;
}
static void klog(const char *fmt, ...) {
    char buf[640]; va_list ap; va_start(ap, fmt);
    vsnprintf(buf, sizeof buf, fmt, ap); va_end(ap);
    fprintf(stderr, "kero-shim [+%lldms] %s\n", nowms(), buf); fflush(stderr);
}

int dlclose(void *handle) {
    klog("dlclose(%p) ignorado", handle);
    return 0;
}

/* --- ruta de salida --- */
static void real_exit_group(int code) { syscall(SYS_exit_group, code); _exit(code); }
void exit(int code) {
    klog("exit(%d) llamado por el juego", code);
    fflush(NULL);
    void (*real_exit)(int) = dlsym(RTLD_NEXT, "exit");
    if (real_exit) real_exit(code);
    real_exit_group(code);
}
void _exit(int code) { klog("_exit(%d) llamado", code); fflush(NULL); real_exit_group(code); }
void _Exit(int code) { klog("_Exit(%d) llamado", code); fflush(NULL); real_exit_group(code); }
void abort(void) { klog("abort() llamado"); fflush(NULL); real_exit_group(134); }

void SDL_Quit(void) {
    klog("SDL_Quit() llamado");
    void (*real)(void) = dlsym(RTLD_NEXT, "SDL_Quit");
    if (real) real();
}
int SDL_ShowSimpleMessageBox(unsigned flags, const char *title, const char *msg, void *win) {
    klog("SDL_ShowSimpleMessageBox flags=%u title=%s msg=%s", flags,
         title?title:"(null)", msg?msg:"(null)");
    int (*real)(unsigned,const char*,const char*,void*) = dlsym(RTLD_NEXT, "SDL_ShowSimpleMessageBox");
    return real ? real(flags, title, msg, win) : 0;
}

/* --- frames y eventos --- */
static long present_count;
void SDL_RenderPresent(void *renderer) {
    present_count++;
    if (present_count <= 3 || (present_count % 600) == 0)
        klog("SDL_RenderPresent n=%ld", present_count);
    void (*real)(void*) = dlsym(RTLD_NEXT, "SDL_RenderPresent");
    if (real) real(renderer);
}
int SDL_PollEvent(void *event) {
    int (*real)(void*) = dlsym(RTLD_NEXT, "SDL_PollEvent");
    int r = real ? real(event) : 0;
    if (r && event) {
        unsigned type = *(unsigned *)event;
        /* SDL_QUIT=0x100, KEYDOWN=0x300, KEYUP=0x301, WINDOWEVENT=0x200 */
        if (type == 0x100)
            klog("SDL_PollEvent QUIT presents=%ld", present_count);
        else if (type == 0x300 || type == 0x301) {
            static int keys; if (keys < 40) { keys++;
                klog("%s scancode=%d presents=%ld", type==0x300?"KEYDOWN":"KEYUP",
                     ((int*)event)[4], present_count); }
        }
        else if (type == 0x200) {
            static int wins; if (wins < 10) { wins++;
                klog("WINDOWEVENT subtype=%d presents=%ld",
                     ((unsigned char*)event)[12], present_count); }
        }
    }
    return r;
}

/* --- hilos --- */
int pthread_create(void *thread, const void *attr, void *(*start)(void*), void *arg) {
    klog("pthread_create start=%p", (void*)start);
    int (*real)(void*,const void*,void*(*)(void*),void*) = dlsym(RTLD_NEXT, "pthread_create");
    return real ? real(thread, attr, start, arg) : -1;
}

/* --- archivos fallidos (fuera de rutas del sistema) --- */
static int interesting(const char *p) {
    if (!p) return 0;
    if (!strncmp(p, "/usr/", 5) || !strncmp(p, "/etc/", 5) ||
        !strncmp(p, "/proc/", 6) || !strncmp(p, "/sys/", 5) ||
        !strncmp(p, "/dev/", 5)) return 0;
    return 1;
}
static int in_fopen;
FILE *fopen(const char *path, const char *mode) {
    FILE *(*real)(const char*,const char*) = dlsym(RTLD_NEXT, "fopen");
    if (!real || in_fopen) return NULL;
    in_fopen = 1;
    FILE *f = real(path, mode);
    int e = errno;
    in_fopen = 0;
    if (!f && interesting(path)) klog("fopen FALLO %s mode=%s errno=%d %s", path, mode?mode:"?", e, strerror(e));
    errno = e;
    return f;
}
FILE *fopen64(const char *path, const char *mode) { return fopen(path, mode); }

int open(const char *path, int flags, ...) {
    mode_t mode = 0;
    if (flags & (O_CREAT | O_TMPFILE)) { va_list ap; va_start(ap, flags); mode = va_arg(ap, mode_t); va_end(ap); }
    int (*real)(const char*,int,...) = dlsym(RTLD_NEXT, "open");
    if (!real) return -1;
    int fd = real(path, flags, mode);
    int e = errno;
    if (fd < 0 && interesting(path)) klog("open FALLO %s flags=0x%x errno=%d %s", path, flags, e, strerror(e));
    errno = e;
    return fd;
}
int open64(const char *path, int flags, ...) {
    mode_t mode = 0;
    if (flags & (O_CREAT | O_TMPFILE)) { va_list ap; va_start(ap, flags); mode = va_arg(ap, mode_t); va_end(ap); }
    return open(path, flags, mode);
}
int openat(int dirfd, const char *path, int flags, ...) {
    mode_t mode = 0;
    if (flags & (O_CREAT | O_TMPFILE)) { va_list ap; va_start(ap, flags); mode = va_arg(ap, mode_t); va_end(ap); }
    int (*real)(int,const char*,int,...) = dlsym(RTLD_NEXT, "openat");
    if (!real) return -1;
    int fd = real(dirfd, path, flags, mode);
    int e = errno;
    if (fd < 0 && interesting(path)) klog("openat FALLO dirfd=%d %s flags=0x%x errno=%d %s", dirfd, path, flags, e, strerror(e));
    errno = e;
    return fd;
}
