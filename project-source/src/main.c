/*
 * NHL 98 â€” desktop host shim.
 *
 * Identity and hooks, nothing else. The host itself is the framework's
 * (snesrecomp/runner/src/desktop/host_main.h): the pre-boot launcher, ROM
 * resolution and digest checks, config.ini and keybinds.ini, the window and
 * the SDL / OpenGL presenters, audio, gamepads, the in-game save-state
 * browser and rewind filmstrip, the OSD, the pacing clock, crash handlers and
 * the post-mortem report, mod packages, Generate & rebuild, and the netplay
 * barrier when the project is built with it. A fix there reaches this
 * project on a submodule pull; nothing in this file needs to change for it.
 *
 * This file used to BE the host -- a ~700-line copy made at scaffold time --
 * so every project scaffolded before a fix kept the bug. Two ports of the
 * same game, a week apart, had different hosts.
 *
 * Nothing here ever ships a ROM. The player supplies one; the host makes
 * that easy (launcher, then positional argument, then a copy beside the
 * executable, then the rom.cfg cache, then a file picker) and checks what it
 * is handed against the digests in rom_identity.txt.
 *
 * Grow this file only with what is specific to THIS title: a custom
 * presenter (prepare_frame / draw_frame), an SPC player, a pacing rule
 * (keep_pacing_debt), a Mods provider. See SnesDesktopHostGame for the
 * complete list of hooks and what each is for.
 */

#include "host_main.h"
#include "game_rtl.h"
#include "nhl98_achievements.h"
#include "snesrecomp_rom_identity.h"  /* generated from rom_identity.txt */

#ifndef __ANDROID__
#define SDL_MAIN_HANDLED 1
#endif
#include "desktop/sdl_compat.h"
#ifdef __ANDROID__
/* SDLActivity loads libmain.so and dlsyms its SDL_main. */
#define main SDL_main
#endif

#ifndef SNES_GAME_VERSION
#define SNES_GAME_VERSION "dev"
#endif

static const char kReleaseDefaultConfig[] =
    "[Graphics]\n"
    "OutputMethod=SDL-Software\n"
    "PixelFilter=None\n"
    "LinearFiltering=0\n"
    "Shader=\n"
    "NewRenderer=0\n"
    "WindowSize=1024x768\n"
    "WindowScale=3\n"
    "Fullscreen=1\n"
    "Widescreen=0\n"
    "IgnoreAspectRatio=0\n"
    "DisplayAspect=4:3\n"
    "[Sound]\n"
    "EnableAudio=1\n"
    "Volume=75\n"
    "AudioFreq=32040\n"
    "AudioChannels=2\n"
    "AudioSamples=512\n"
    "[General]\n"
    "DisableFrameDelay=0\n"
    "RunAhead=0\n"
    "Autosave=0\n"
    "[GamepadMap]\n"
    "EnableGamepad1=true\n"
    "EnableGamepad2=true\n";

static void AchievementFrame(const SnesDesktopHostFrameStats *frame) {
    (void)frame; Nhl98AchievementsFrame();
}
static const SnesDesktopHostGame kGameHost = {
    .default_config_ini = kReleaseDefaultConfig,
    .on_rom_loaded = Nhl98AchievementsInit,
    .on_shutdown = Nhl98AchievementsShutdown,
    .after_run_frame = AchievementFrame,
    .display_name        = "NHL 98",
    .window_title        = "NHL 98 - Release 1.3.2",
    .region              = SNESRECOMP_ROM_REGION,
    .rom_file            = SNESRECOMP_ROM_FILE,
    .expected_sha256_hex = SNESRECOMP_ROM_EXPECTED_SHA256,
    .expected_crc32_hex  = SNESRECOMP_ROM_EXPECTED_CRC32,
    .game_id             = SNESRECOMP_ROM_GAME_ID,
    .build_version       = SNES_GAME_VERSION,
    .game_info           = &kGameInfo,
    .num_players         = 2,
    /* Battery-backed SRAM shows the launcher's SAVES panel. Leave NULL for a
     * title without one. The path is exe-relative. */
    .sram_path           = "saves/save.srm",
};

#ifndef __ANDROID__
#undef main   /* desktop: keep plain main() even if SDL_main.h remapped it */
#endif
int main(int argc, char **argv)
{
    Nhl98AchievementsArguments(argc,argv);
    return snesrecomp_desktop_main(&kGameHost, argc, argv);
}
