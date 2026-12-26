/* libasound nulo FUNCIONAL x86_64 + diagnostico v1.9, quiet v2.0.
   v1.8: open/hw/sw/prepare/hint y salida sin start/writei en el log, pero
   writei/avail/poll/mmap/state NO se registraban: el hilo de audio pudo
   estar escribiendo en silencio. Ademas el juego no imprime "Audio device
   open/start failed" en el log RG, senal de que ma_device_init/start
   pudieron tener exito y la salida ser por otra via.
   v1.9 registra TODA llamada con timestamp, argumentos y retorno; las
   repetitivas (writei/avail/poll/state/mmap) cuentan: primeras 30 y
   luego cada 500. Una sola pasada en el lanzador. */
#define _GNU_SOURCE
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <poll.h>
#include <stdio.h>
#include <stdarg.h>

static long long t0ms;
static long long nowms(void) {
    struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
    long long ms = (long long)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
    if (!t0ms) t0ms = ms;
    return ms - t0ms;
}
static void klog(const char *fmt, ...) {
    char buf[512]; va_list ap; va_start(ap, fmt);
    vsnprintf(buf, sizeof buf, fmt, ap); va_end(ap);
    if (getenv("KERO_FAKE_ALSA_QUIET")) {
        int keep = !strncmp(buf,"open name=",10) || !strncmp(buf,"hw_params pcm",13) ||
                   !strncmp(buf,"prepare ",8) || !strncmp(buf,"close pcm#1",11) ||
                   (strstr(buf,"writei") && (strstr(buf,"(n=1)") || strstr(buf,"(n=500)")));
        if (!keep) return;
    }
    fprintf(stderr, "kero-fake-alsa [+%lldms] %s\n", nowms(), buf); fflush(stderr);
}
static int cnt_writei, cnt_readi, cnt_avail, cnt_availupd, cnt_pollcnt,
           cnt_polldesc, cnt_pollrev, cnt_state, cnt_mmapb, cnt_mmapc, cnt_wait;
static int show(int c) { return c <= 30 || (c % 500) == 0; }

typedef struct {
    unsigned rate; unsigned channels; int format;
    unsigned long buffer; unsigned periods; int access;
    int pipefd[2]; int state; unsigned char *mmapbuf;
    struct { void *addr; unsigned first; unsigned step; } areas[2];
    int id;
} kpcm;
typedef struct {
    int format; unsigned channels; unsigned rate;
    unsigned long buffer; unsigned periods; int access;
} khw;
static int next_id = 1;

static void pace(kpcm *p, unsigned long frames) {
    unsigned rate = (p && p->rate) ? p->rate : 48000;
    if (!frames) return;
    long ns = (long)((double)frames * 1000000000.0 / (double)rate);
    if (ns > 200000000L) ns = 200000000L;
    struct timespec ts = { ns / 1000000000L, ns % 1000000000L };
    nanosleep(&ts, NULL);
}

int snd_card_get_index(const char *name) { klog("card_get_index(%s) -> 0", name?name:"(null)"); return 0; }
int snd_config_update_free_global(void) { klog("config_update_free_global() -> 0"); return 0; }

int snd_device_name_hint(int card, const char *iface, void ***hints) {
    klog("hint card=%d iface=%s", card, iface?iface:"(null)");
    void **h = calloc(2, sizeof(void *));
    if (!h) return -1;
    h[0] = (void *)"default"; h[1] = NULL; *hints = h;
    return 0;
}
char *snd_device_name_get_hint(const void *hint, const char *id) {
    (void)hint;
    const char *r = NULL;
    if (id && strcmp(id, "DESC") == 0) r = "Kero Null Audio";
    else if (id && strcmp(id, "IOID") == 0) r = NULL;
    else r = "default";
    klog("get_hint id=%s -> %s", id?id:"(null)", r?r:"(null)");
    return r ? strdup(r) : NULL;
}
int snd_device_name_free_hint(void **hints) { klog("free_hint"); free(hints); return 0; }

int snd_pcm_open(void **pcm, const char *name, int stream, int mode) {
    kpcm *p = calloc(1, sizeof(kpcm));
    if (!p) { klog("open %s -> -1 (calloc)", name?name:"(null)"); return -1; }
    p->rate = 48000; p->channels = 2; p->format = 2;
    p->buffer = 4096; p->periods = 4; p->access = 3;
    p->pipefd[0] = p->pipefd[1] = -1; p->state = 1; p->id = next_id++;
    p->mmapbuf = calloc(1, 4096*2*4);
    if (pipe(p->pipefd) == 0) { char b = 1; (void)!write(p->pipefd[1], &b, 1); }
    *pcm = p;
    klog("open name=%s stream=%d mode=%d -> pcm#%d %p", name?name:"(null)", stream, mode, p->id, (void*)p);
    return 0;
}
int snd_pcm_close(kpcm *p) {
    klog("close pcm#%d", p ? p->id : -1);
    if (p) {
        if (p->pipefd[0] >= 0) close(p->pipefd[0]);
        if (p->pipefd[1] >= 0) close(p->pipefd[1]);
        free(p->mmapbuf); free(p);
    }
    return 0;
}
int snd_pcm_prepare(kpcm *p) { klog("prepare pcm#%d", p?p->id:-1); if(p)p->state=2; return 0; }
int snd_pcm_start(kpcm *p) { klog("start pcm#%d", p?p->id:-1); if(p)p->state=3; return 0; }
int snd_pcm_drop(kpcm *p) { klog("drop pcm#%d", p?p->id:-1); if(p)p->state=1; return 0; }
int snd_pcm_drain(kpcm *p) { klog("drain pcm#%d", p?p->id:-1); return 0; }
int snd_pcm_reset(kpcm *p) { klog("reset pcm#%d", p?p->id:-1); return 0; }
int snd_pcm_nonblock(kpcm *p, int nonblock) { klog("nonblock pcm#%d %d", p?p->id:-1, nonblock); return 0; }
int snd_pcm_state(kpcm *p) { int s = p ? p->state : 2; if (show(++cnt_state)) klog("state pcm#%d -> %d (n=%d)", p?p->id:-1, s, cnt_state); return s; }
int snd_pcm_recover(kpcm *p, int err, int silent) { klog("recover pcm#%d err=%d silent=%d", p?p->id:-1, err, silent); if(p)p->state=2; return 0; }
long snd_pcm_avail(kpcm *p) { long v = p ? (long)p->buffer : 4096; if (show(++cnt_avail)) klog("avail pcm#%d -> %ld (n=%d)", p?p->id:-1, v, cnt_avail); return v; }
long snd_pcm_avail_update(kpcm *p) { long v = p ? (long)p->buffer : 4096; if (show(++cnt_availupd)) klog("avail_update pcm#%d -> %ld (n=%d)", p?p->id:-1, v, cnt_availupd); return v; }
int snd_pcm_wait(kpcm *p, int timeout) { if (show(++cnt_wait)) klog("wait pcm#%d timeout=%d -> 1 (n=%d)", p?p->id:-1, timeout, cnt_wait); pace(p, 256); return 1; }
long snd_pcm_writei(kpcm *p, const void *buffer, unsigned long frames) {
    (void)buffer;
    if (show(++cnt_writei)) klog("writei pcm#%d frames=%lu -> %lu (n=%d)", p?p->id:-1, frames, frames, cnt_writei);
    pace(p, frames); return (long)frames;
}
long snd_pcm_readi(kpcm *p, void *buffer, unsigned long frames) {
    unsigned ch = (p && p->channels) ? p->channels : 2;
    if (buffer) memset(buffer, 0, frames * ch * 2);
    if (show(++cnt_readi)) klog("readi pcm#%d frames=%lu (n=%d)", p?p->id:-1, frames, cnt_readi);
    pace(p, frames); return (long)frames;
}
int snd_pcm_mmap_begin(kpcm *p, const void **areas, unsigned long *offset, unsigned long *frames) {
    if (!p || !areas || !offset || !frames) return -1;
    if (!p->mmapbuf) p->mmapbuf = calloc(1, 4096*2*4);
    if (!p->mmapbuf) return -1;
    unsigned ch = p->channels ? p->channels : 2;
    for (unsigned i=0;i<2;i++) { p->areas[i].addr=p->mmapbuf; p->areas[i].first=i*16; p->areas[i].step=ch*16; }
    *areas = p->areas; *offset = 0;
    unsigned long req = *frames;
    if (*frames==0 || *frames>4096) *frames = 1024;
    if (show(++cnt_mmapb)) klog("mmap_begin pcm#%d req=%lu -> frames=%lu offset=0 (n=%d)", p->id, req, *frames, cnt_mmapb);
    return 0;
}
long snd_pcm_mmap_commit(kpcm *p, unsigned long offset, unsigned long frames) {
    if (show(++cnt_mmapc)) klog("mmap_commit pcm#%d offset=%lu frames=%lu (n=%d)", p?p->id:-1, offset, frames, cnt_mmapc);
    pace(p, frames); return (long)frames;
}
void *snd_pcm_get_chmap(kpcm *p) { klog("get_chmap pcm#%d -> NULL", p?p->id:-1); return NULL; }

int snd_pcm_poll_descriptors_count(kpcm *p) { if (show(++cnt_pollcnt)) klog("poll_descriptors_count pcm#%d -> 1 (n=%d)", p?p->id:-1, cnt_pollcnt); return 1; }
int snd_pcm_poll_descriptors(kpcm *p, struct pollfd *pfds, unsigned space) {
    if (!pfds || space < 1) return -1;
    pfds[0].fd = (p && p->pipefd[0] >= 0) ? p->pipefd[0] : 0;
    pfds[0].events = POLLIN | POLLOUT; pfds[0].revents = 0;
    if (show(++cnt_polldesc)) klog("poll_descriptors pcm#%d space=%u -> fd=%d events=0x%x (n=%d)", p?p->id:-1, space, pfds[0].fd, pfds[0].events, cnt_polldesc);
    return 1;
}
int snd_pcm_poll_descriptors_revents(kpcm *p, struct pollfd *pfds, unsigned nfds, unsigned short *revents) {
    (void)pfds;
    if (revents) *revents = POLLOUT;
    if (show(++cnt_pollrev)) klog("poll_revents pcm#%d nfds=%u -> POLLOUT (n=%d)", p?p->id:-1, nfds, cnt_pollrev);
    return 0;
}

size_t snd_pcm_info_sizeof(void) { klog("info_sizeof -> 1024"); return 1024; }
int snd_pcm_info(kpcm *p, void *info) { klog("info pcm#%d", p?p->id:-1); if (info) memset(info, 0, 1024); return 0; }
const char *snd_pcm_info_get_name(const void *info) { (void)info; klog("info_get_name -> Kero Null Audio"); return "Kero Null Audio"; }

size_t snd_pcm_hw_params_sizeof(void) { klog("hw_params_sizeof -> 1024"); return 1024; }
static khw *hw(void *params) { return (khw *)params; }
int snd_pcm_hw_params_any(kpcm *p, void *params) {
    khw *h = hw(params);
    h->format = 2; h->channels = 2; h->rate = 48000;
    h->buffer = 4096; h->periods = 4; h->access = 3;
    klog("hw_params_any pcm#%d -> fmt=2 ch=2 rate=48000 buf=4096 per=4 acc=3", p?p->id:-1);
    return 0;
}
int snd_pcm_hw_params(kpcm *p, void *params) {
    khw *h = hw(params);
    klog("hw_params pcm#%d fmt=%d ch=%u rate=%u buf=%lu per=%u acc=%d", p?p->id:-1,
         h->format, h->channels, h->rate, h->buffer, h->periods, h->access);
    if (p) { p->rate = h->rate; p->channels = h->channels; p->format = h->format;
             p->buffer = h->buffer; p->periods = h->periods; p->access = h->access; }
    return 0;
}
int snd_pcm_hw_params_set_access(kpcm *p, void *params, int access) {
    klog("hw_set_access pcm#%d access=%d", p?p->id:-1, access);
    hw(params)->access = access; return 0;
}
int snd_pcm_hw_params_get_access(const void *params, int *access) { *access = hw((void *)params)->access; klog("hw_get_access -> %d", *access); return 0; }
int snd_pcm_hw_params_set_format(kpcm *p, void *params, int format) { klog("hw_set_format pcm#%d fmt=%d", p?p->id:-1, format); hw(params)->format = format; return 0; }
int snd_pcm_hw_params_set_format_first(kpcm *p, void *params, int *format) {
    klog("hw_set_format_first pcm#%d fmt=%d", p?p->id:-1, format?*format:-1);
    if (format) hw(params)->format = *format; return 0;
}
int snd_pcm_hw_params_get_format(const void *params, int *format) { *format = hw((void *)params)->format; klog("hw_get_format -> %d", *format); return 0; }
int snd_pcm_hw_params_test_format(kpcm *p, void *params, int format) { (void)params; klog("hw_test_format pcm#%d fmt=%d -> 0", p?p->id:-1, format); return 0; }
size_t snd_pcm_format_mask_sizeof(void) { klog("format_mask_sizeof -> 32"); return 32; }
int snd_pcm_format_mask_test(const void *mask, int format) { (void)mask; klog("format_mask_test fmt=%d -> 1", format); return 1; }
void snd_pcm_hw_params_get_format_mask(void *params, void *mask) {
    (void)params; if (mask) memset(mask, 0xff, 32); klog("hw_get_format_mask -> all");
}
int snd_pcm_hw_params_set_channels(kpcm *p, void *params, unsigned channels) {
    klog("hw_set_channels pcm#%d ch=%u", p?p->id:-1, channels);
    hw(params)->channels = channels; return 0;
}
int snd_pcm_hw_params_set_channels_near(kpcm *p, void *params, unsigned *channels) {
    klog("hw_set_channels_near pcm#%d ch=%u", p?p->id:-1, channels?*channels:0);
    if (channels) hw(params)->channels = *channels; return 0;
}
int snd_pcm_hw_params_set_channels_minmax(kpcm *p, void *params, unsigned *min, unsigned *max) {
    (void)params; if (min) *min = 1; if (max) *max = 2;
    klog("hw_set_channels_minmax pcm#%d -> 1..2", p?p->id:-1); return 0;
}
int snd_pcm_hw_params_get_channels(const void *params, unsigned *channels) { *channels = hw((void *)params)->channels; klog("hw_get_channels -> %u", *channels); return 0; }
int snd_pcm_hw_params_get_channels_min(const void *params, unsigned *channels) { (void)params; *channels = 1; klog("hw_get_channels_min -> 1"); return 0; }
int snd_pcm_hw_params_get_channels_max(const void *params, unsigned *channels) { (void)params; *channels = 2; klog("hw_get_channels_max -> 2"); return 0; }
int snd_pcm_hw_params_test_channels(kpcm *p, void *params, unsigned channels) { (void)params; klog("hw_test_channels pcm#%d ch=%u -> 0", p?p->id:-1, channels); return 0; }
int snd_pcm_hw_params_set_rate_resample(kpcm *p, void *params, unsigned val) { (void)params; klog("hw_set_rate_resample pcm#%d val=%u", p?p->id:-1, val); return 0; }
int snd_pcm_hw_params_set_rate(kpcm *p, void *params, unsigned rate, int dir) {
    klog("hw_set_rate pcm#%d rate=%u dir=%d", p?p->id:-1, rate, dir);
    hw(params)->rate = rate; return 0;
}
int snd_pcm_hw_params_set_rate_near(kpcm *p, void *params, unsigned *rate, int *dir) {
    klog("hw_set_rate_near pcm#%d rate=%u", p?p->id:-1, rate?*rate:0);
    if (rate) hw(params)->rate = *rate; if (dir) *dir = 0; return 0;
}
int snd_pcm_hw_params_get_rate(const void *params, unsigned *rate, int *dir) {
    *rate = hw((void *)params)->rate; if (dir) *dir = 0; klog("hw_get_rate -> %u", *rate); return 0;
}
int snd_pcm_hw_params_get_rate_min(const void *params, unsigned *rate, int *dir) {
    (void)params; *rate = 8000; if (dir) *dir = 0; klog("hw_get_rate_min -> 8000"); return 0;
}
int snd_pcm_hw_params_get_rate_max(const void *params, unsigned *rate, int *dir) {
    (void)params; *rate = 48000; if (dir) *dir = 0; klog("hw_get_rate_max -> 48000"); return 0;
}
int snd_pcm_hw_params_test_rate(kpcm *p, void *params, unsigned rate, int dir) {
    (void)params; klog("hw_test_rate pcm#%d rate=%u dir=%d -> 0", p?p->id:-1, rate, dir); return 0;
}
int snd_pcm_hw_params_set_buffer_size_near(kpcm *p, void *params, unsigned long *size) {
    klog("hw_set_buffer_size_near pcm#%d size=%lu", p?p->id:-1, size?*size:0);
    if (size) hw(params)->buffer = *size; return 0;
}
int snd_pcm_hw_params_get_buffer_size(const void *params, unsigned long *size) { *size = hw((void *)params)->buffer; klog("hw_get_buffer_size -> %lu", *size); return 0; }
int snd_pcm_hw_params_set_periods_near(kpcm *p, void *params, unsigned *periods, int *dir) {
    klog("hw_set_periods_near pcm#%d periods=%u", p?p->id:-1, periods?*periods:0);
    if (periods) hw(params)->periods = *periods; if (dir) *dir = 0; return 0;
}
int snd_pcm_hw_params_get_periods(const void *params, unsigned *periods, int *dir) {
    *periods = hw((void *)params)->periods; if (dir) *dir = 0; klog("hw_get_periods -> %u", *periods); return 0;
}

size_t snd_pcm_sw_params_sizeof(void) { klog("sw_params_sizeof -> 1024"); return 1024; }
int snd_pcm_sw_params_current(kpcm *p, void *params) { klog("sw_params_current pcm#%d", p?p->id:-1); if (params) memset(params, 0, 1024); return 0; }
int snd_pcm_sw_params(kpcm *p, void *params) { (void)params; klog("sw_params pcm#%d", p?p->id:-1); return 0; }
int snd_pcm_sw_params_get_boundary(const void *params, unsigned long *boundary) {
    (void)params; if (boundary) *boundary = 1UL << 30; klog("sw_get_boundary -> %lu", boundary?*boundary:0); return 0;
}
int snd_pcm_sw_params_set_avail_min(kpcm *p, void *params, unsigned long val) { (void)params; klog("sw_set_avail_min pcm#%d val=%lu", p?p->id:-1, val); return 0; }
int snd_pcm_sw_params_set_start_threshold(kpcm *p, void *params, unsigned long val) { (void)params; klog("sw_set_start_threshold pcm#%d val=%lu", p?p->id:-1, val); return 0; }
int snd_pcm_sw_params_set_stop_threshold(kpcm *p, void *params, unsigned long val) { (void)params; klog("sw_set_stop_threshold pcm#%d val=%lu", p?p->id:-1, val); return 0; }
