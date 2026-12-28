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
#include "snes_rewind.h"
static void AndroidPerformanceDefaults(void){snes_rewind_set_defaults(false,6,6);}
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
    "OutputMethod=SDL\n"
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
    "AudioSamples=1024\n"
    "[General]\n"
    "DisableFrameDelay=0\n"
    "RunAhead=0\n"
    "Autosave=0\n"
    "[GamepadMap]\n"
    "EnableGamepad1=true\n"
    "EnableGamepad2=true\n";

#include "audio_trace.h"
#include <stdio.h>
static void AndroidAudioDiagnostics(const SnesDesktopHostFrameStats *frame) {
  Nhl98AchievementsFrame();
  static unsigned first_frame;
  if(frame->frame==1u) first_frame=0;
  if (!first_frame || frame->frame % 60u == 0u) {
    AudioTraceStats st; audio_trace_get_stats(&st);
    FILE *f=fopen("audio-diagnostics.csv",first_frame?"a":"w");
    if(f){
      if(!first_frame) fputs("frame,wall_ms,produced,consumed,underflows,priming,missing_frames,dropped_audible,queued,output_rate\n",f);
      fprintf(f,"%u,%llu,%llu,%llu,%llu,%llu,%llu,%llu,%u,%d\n",
        frame->frame,(unsigned long long)audio_trace_wall_ms(),
        (unsigned long long)st.produced,(unsigned long long)st.consumed,
        (unsigned long long)st.output_underflows,(unsigned long long)st.output_priming,
        (unsigned long long)st.output_missing_frames,(unsigned long long)st.dropped_audible,
        st.occupancy_current,frame->audio_output_rate);
      fclose(f);
    }
    first_frame=1;
  }
}
static const SnesDesktopHostGame kGameHost = {
    .default_config_ini = kReleaseDefaultConfig,
    .on_rom_loaded = Nhl98AchievementsInit,
    .on_shutdown = Nhl98AchievementsShutdown,
    .after_config = AndroidPerformanceDefaults,
    .after_run_frame = AndroidAudioDiagnostics,
    .display_name        = "NHL 98",
    .window_title        = "NHL 98 by edremix",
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
