/*
 * arch_exit sample for KallistiOS (Dreamcast)
 *
 * コントローラーで終了方法 (exit path) を選び、arch_exit() でプログラムを終了する。
 *
 *   A     : ARCH_EXIT_MENU   -> BIOS メニュー (時計/VMU 画面) へ戻る
 *   B     : ARCH_EXIT_REBOOT -> 本体をリブート (起動アニメーションから)
 *   X     : ARCH_EXIT_RETURN -> ローダー (dcload など) へ戻る ※既定値
 *   START : 現在の設定のまま arch_exit() を呼ぶ
 *
 * arch_exit() は内部で exit(EXIT_SUCCESS) を呼び、KOS のシャットダウン
 * (atexit ハンドラ・デストラクタ・各ドライバの停止) を行った後、
 * arch_set_exit_path() で設定した経路で制御を手放す。決して戻ってこない。
 */
#include <kos.h>
#include <stdio.h>
#include <stdlib.h>

#define FONT_W     BFONT_THIN_WIDTH
#define FONT_H     BFONT_HEIGHT
#define LINE(n)    (24 + (n) * (FONT_H + 4))

static int exit_path = ARCH_EXIT_RETURN; /* KOS の既定値と同じ */

static const char *path_name(int path) {
    switch(path) {
        case ARCH_EXIT_MENU:   return "ARCH_EXIT_MENU   (BIOS menu)";
        case ARCH_EXIT_REBOOT: return "ARCH_EXIT_REBOOT (reboot)";
        case ARCH_EXIT_RETURN: return "ARCH_EXIT_RETURN (loader)";
        default:               return "?";
    }
}

static void draw_line(int line, uint32_t color, const char *str) {
    bfont_set_foreground_color(color);
    bfont_draw_str(vram_s + LINE(line) * vid_mode->width + 24,
                   vid_mode->width, true, str);
}

static void draw_screen(const char *status) {
    char buf[96];

    vid_clear(0, 0, 0);
    draw_line(0,  0xFFFFFF00, "KallistiOS arch_exit() sample");
    draw_line(2,  0xFFFFFFFF, "A     : exit to BIOS menu");
    draw_line(3,  0xFFFFFFFF, "B     : reboot");
    draw_line(4,  0xFFFFFFFF, "X     : return to loader");
    draw_line(5,  0xFFFFFFFF, "START : arch_exit() with current path");

    snprintf(buf, sizeof(buf), "path: %s", path_name(exit_path));
    draw_line(7,  0xFF00FFFF, buf);
    if(status)
        draw_line(9, 0xFFFF8080, status);
}

/* atexit() で登録した関数は arch_exit() -> exit() の中で呼ばれる */
static void on_exit_handler(void) {
    printf("atexit handler: shutting down via %s\n", path_name(exit_path));
}

static void do_exit(int path) {
    char buf[96];

    exit_path = path;
    arch_set_exit_path(exit_path);

    snprintf(buf, sizeof(buf), "arch_exit() in 1 sec...");
    draw_screen(buf);
    printf("calling arch_exit() with %s\n", path_name(exit_path));
    thd_sleep(1000);

    arch_exit(); /* ここから先には戻らない */
}

int main(int argc, char **argv) {
    uint32_t prev = 0;
    (void)argc;
    (void)argv;

    atexit(on_exit_handler);
    bfont_set_background_color(0xFF000000);
    draw_screen(NULL);
    printf("arch_exit sample started\n");

    for(;;) {
        uint32_t buttons = 0;

        MAPLE_FOREACH_BEGIN(MAPLE_FUNC_CONTROLLER, cont_state_t, st)
            buttons |= st->buttons;
        MAPLE_FOREACH_END()

        /* 押した瞬間だけ反応させる */
        uint32_t pressed = buttons & ~prev;
        prev = buttons;

        if(pressed & CONT_A)
            do_exit(ARCH_EXIT_MENU);
        else if(pressed & CONT_B)
            do_exit(ARCH_EXIT_REBOOT);
        else if(pressed & CONT_X)
            do_exit(ARCH_EXIT_RETURN);
        else if(pressed & CONT_START)
            do_exit(exit_path);

        vid_waitvbl();
    }

    return 0;
}
