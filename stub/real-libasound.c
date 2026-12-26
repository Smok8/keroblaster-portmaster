/* Wrapper libasound x86_64 v2.2: reenvia al libasound real del firmware
   (envuelto por box64) forzando acceso RW_INTERLEAVED sin mmap.
   Motivo: v2.1 ALSA real hw abrio y el hilo de audio vivio 29 s sin
   errores, pero sin sonido. Leccion Momodora/Dr. Atominus en esta misma
   RG: OpenAL con mmap=false suena, mmap bajo box86/box64 es sospechoso.
   el talleraudio elige MMAP si el dispositivo lo ofrece; aqui se fuerza RW
   para que escriba con snd_pcm_writei, y se registra open/set_access/
   writei (frames, retorno y pico int16) para saber si llega audio. */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

static void klog(const char *fmt, ...) {
    char buf[512]; va_list ap; va_start(ap, fmt);
    vsnprintf(buf, sizeof buf, fmt, ap); va_end(ap);
    fprintf(stderr, "kero-real-alsa %s\n", buf); fflush(stderr);
}
static void *real_handle(void) {
    static void *h; static int tried;
    if (!tried) {
        tried = 1;
        const char *env = getenv("KERO_REAL_ALSA");
        if (env && *env) h = dlopen(env, RTLD_NOW | RTLD_GLOBAL);
        const char *paths[] = {
            "/usr/lib64/libasound.so.2", "/usr/lib/libasound.so.2",
            "/lib64/libasound.so.2", "/lib/libasound.so.2",
            "/usr/lib/aarch64-linux-gnu/libasound.so.2",
            "/lib/aarch64-linux-gnu/libasound.so.2",
            "/usr/lib/x86_64-linux-gnu/libasound.so.2",
            "/lib/x86_64-linux-gnu/libasound.so.2", NULL };
        for (int i = 0; paths[i] && !h; i++) h = dlopen(paths[i], RTLD_NOW | RTLD_GLOBAL);
        klog("dlopen libasound real -> %p%s", h, h ? "" : " FALLO");
    }
    return h;
}
typedef uintptr_t (*fn4)(uintptr_t, uintptr_t, uintptr_t, uintptr_t);
static uintptr_t fwd(const char *name, uintptr_t a, uintptr_t b, uintptr_t c, uintptr_t d) {
    void *h = real_handle();
    if (!h) return (uintptr_t)-1;
    fn4 f = (fn4)dlsym(h, name);
    if (!f) { klog("dlsym %s FALLO", name); return (uintptr_t)-1; }
    return f(a, b, c, d);
}
#define F0(n) uintptr_t n(void){return fwd(#n,0,0,0,0);}
#define F1(n) uintptr_t n(uintptr_t a){return fwd(#n,a,0,0,0);}
#define F2(n) uintptr_t n(uintptr_t a,uintptr_t b){return fwd(#n,a,b,0,0);}
#define F3(n) uintptr_t n(uintptr_t a,uintptr_t b,uintptr_t c){return fwd(#n,a,b,c,0);}
#define F4(n) uintptr_t n(uintptr_t a,uintptr_t b,uintptr_t c,uintptr_t d){return fwd(#n,a,b,c,d);}

uintptr_t snd_pcm_open(uintptr_t pcm, uintptr_t name, uintptr_t stream, uintptr_t mode) {
    uintptr_t r = fwd("snd_pcm_open", pcm, name, stream, mode);
    klog("open name=%s stream=%lu mode=%lu -> %ld", name ? (const char*)name : "(null)",
         (unsigned long)stream, (unsigned long)mode, (long)r);
    return r;
}
uintptr_t snd_pcm_hw_params_set_access(uintptr_t pcm, uintptr_t params, uintptr_t access) {
    /* 0/1/2 = MMAP_*, 3 = RW_INTERLEAVED, 4 = RW_NONINTERLEAVED */
    klog("set_access pedido=%lu -> forzado 3 RW_INTERLEAVED sin mmap", (unsigned long)access);
    return fwd("snd_pcm_hw_params_set_access", pcm, params, 3, 0);
}
uintptr_t snd_pcm_writei(uintptr_t pcm, uintptr_t buffer, uintptr_t frames) {
    static long cnt;
    uintptr_t r = fwd("snd_pcm_writei", pcm, buffer, frames, 0);
    cnt++;
    if (cnt <= 5 || (cnt % 500) == 0) {
        int peak = 0;
        if (buffer && frames) {
            const short *s = (const short*)buffer;
            unsigned long n = frames * 2; if (n > 8192) n = 8192;
            for (unsigned long i = 0; i < n; i++) { int v = s[i] < 0 ? -s[i] : s[i]; if (v > peak) peak = v; }
        }
        klog("writei frames=%lu -> %ld pico_int16=%d (n=%ld)",
             (unsigned long)frames, (long)r, peak, cnt);
    }
    return r;
}
uintptr_t snd_pcm_mmap_begin(uintptr_t pcm, uintptr_t areas, uintptr_t off, uintptr_t frames) {
    klog("mmap_begin llamado (no deberia con RW forzado)");
    return fwd("snd_pcm_mmap_begin", pcm, areas, off, frames);
}

F1(snd_card_get_index)
F0(snd_config_update_free_global)
F1(snd_device_name_free_hint)
F2(snd_device_name_get_hint)
F3(snd_device_name_hint)
F1(snd_pcm_avail)
F1(snd_pcm_avail_update)
F1(snd_pcm_close)
F1(snd_pcm_drain)
F1(snd_pcm_drop)
F0(snd_pcm_format_mask_sizeof)
F2(snd_pcm_format_mask_test)
F1(snd_pcm_get_chmap)
F2(snd_pcm_hw_params)
F2(snd_pcm_hw_params_any)
F2(snd_pcm_hw_params_get_access)
F2(snd_pcm_hw_params_get_buffer_size)
F2(snd_pcm_hw_params_get_channels)
F2(snd_pcm_hw_params_get_channels_max)
F2(snd_pcm_hw_params_get_channels_min)
F2(snd_pcm_hw_params_get_format)
F2(snd_pcm_hw_params_get_format_mask)
F3(snd_pcm_hw_params_get_periods)
F3(snd_pcm_hw_params_get_rate)
F3(snd_pcm_hw_params_get_rate_max)
F3(snd_pcm_hw_params_get_rate_min)
F3(snd_pcm_hw_params_set_buffer_size_near)
F3(snd_pcm_hw_params_set_channels)
F4(snd_pcm_hw_params_set_channels_minmax)
F3(snd_pcm_hw_params_set_channels_near)
F3(snd_pcm_hw_params_set_format)
F3(snd_pcm_hw_params_set_format_first)
F4(snd_pcm_hw_params_set_periods_near)
F4(snd_pcm_hw_params_set_rate)
F4(snd_pcm_hw_params_set_rate_near)
F3(snd_pcm_hw_params_set_rate_resample)
F0(snd_pcm_hw_params_sizeof)
F3(snd_pcm_hw_params_test_channels)
F3(snd_pcm_hw_params_test_format)
F4(snd_pcm_hw_params_test_rate)
F2(snd_pcm_info)
F1(snd_pcm_info_get_name)
F0(snd_pcm_info_sizeof)
F3(snd_pcm_mmap_commit)
F2(snd_pcm_nonblock)
F4(snd_pcm_poll_descriptors_revents)
F3(snd_pcm_poll_descriptors)
F1(snd_pcm_poll_descriptors_count)
F1(snd_pcm_prepare)
F3(snd_pcm_readi)
F3(snd_pcm_recover)
F1(snd_pcm_reset)
F1(snd_pcm_start)
F1(snd_pcm_state)
F2(snd_pcm_sw_params)
F2(snd_pcm_sw_params_current)
F2(snd_pcm_sw_params_get_boundary)
F3(snd_pcm_sw_params_set_avail_min)
F3(snd_pcm_sw_params_set_start_threshold)
F3(snd_pcm_sw_params_set_stop_threshold)
F0(snd_pcm_sw_params_sizeof)
F2(snd_pcm_wait)
