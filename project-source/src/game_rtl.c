/*
 * NHL 98 — per-game runtime glue.
 *
 * THIS FILE IS THE PORT. Everything else the scaffold produced is layout,
 * build wiring, and packaging; this is where the actual work happens.
 *
 * The framework does not, and cannot, drive an arbitrary SNES game on its
 * own. Two responsibilities always land on the game host:
 *
 *   1. Deciding what "one frame" means for THIS title, and returning from
 *      run_frame() at that boundary. A real ROM's reset vector never
 *      returns — it enters a main loop that waits on vblank — so somebody
 *      has to choose the yield point.
 *   2. Delivering NMI/IRQ at the hardware edge (see
 *      snesrecomp/docs/FRAME_MODEL_HOSTS.md).
 *
 * A new port starts on the framework's beam-aligned driver
 * (runner/src/beam_frame_driver.h): one frame is one PPU field, cut at the
 * beam's vblank edge; interrupts -- raster splits and a coprocessor's IRQ
 * line -- are taken where the beam latches them; parked time still runs the
 * beam, APU and coprocessors; and the field is rasterized from the raster
 * journal with real HDMA. It is the framework's, so a fix to it reaches this
 * port on a submodule pull.
 *
 * This file used to hold its own copy of a simpler driver: frames measured
 * from wherever the CPU last stopped, NMI delivered at an arbitrary beam
 * position, the field drawn with end-of-frame register state. A game that
 * uploads in vblank between INIDISP=$80 and $0F flickered black, and one
 * that chains raster splits fell apart. Replace these calls only for what
 * the driver does not do; MetalWarriorsSNESRecomp's src/mw_rtl.c and
 * GundamWingEndlessDuelSNESRecomp's src/game_rtl.c are developed examples of
 * title-specific drivers.
 */

#include "game_rtl.h"
#include "nhl98_achievements.h"

#include "beam_frame_driver.h"
#include "common_rtl.h"
#include "cpu_state.h"
#include "snes/interp_bridge.h"
#include "snes/snes.h"
#include "snes/apu.h"
#include <stdio.h>
#include <stdlib.h>

extern CpuState g_cpu;
static unsigned diagnostic_frame;

void GameRunOneFrame(void)
{
    /* NHL 98 sends SPC streaming data through HDMA channels 3/4. Deferring
     * those transfers until drawing gives every byte the same APU timestamp
     * and leaves the original NMI waiting for the stream-complete response.
     * Keep the actual transfers on the beam; rendering replays display writes. */
    snes_beam_frame_driver_set_live_hdma(true);
    snes_beam_frame_driver_run_frame();
    ++diagnostic_frame;
    if (getenv("NHL98_DIAGNOSTICS") && diagnostic_frame % 300 == 0) {
        uint32_t pc; bool wai;
        InterpExecutionShare share;
        snes_beam_frame_driver_get_position(&pc, &wai);
        InterpExecutionShareGet(&share);
        fprintf(stderr, "[nhl98] f=%u pc=%06X A=%04X X=%04X Y=%04X S=%04X nmi=%u irq=%u wai=%u aot=%.3f%% apu-in=%02X,%02X,%02X,%02X apu-out=%02X,%02X,%02X,%02X\n",
            diagnostic_frame, pc, g_cpu.A, g_cpu.X, g_cpu.Y, g_cpu.S,
            g_snes->nmiEnabled, g_snes->inIrq, wai, share.aot_cycle_pct,
            g_snes->apu->inPorts[0],g_snes->apu->inPorts[1],g_snes->apu->inPorts[2],g_snes->apu->inPorts[3],
            g_snes->apu->outPorts[0],g_snes->apu->outPorts[1],g_snes->apu->outPorts[2],g_snes->apu->outPorts[3]);
        fprintf(stderr,"[nhl98] IRQ maskI=%u H=%u/%u V=%u/%u latch=%u missed=%u overshot=%u pending-wram=%02X\n",g_cpu._flag_I,g_snes->hIrqEnabled,g_snes->hTimer,g_snes->vIrqEnabled,g_snes->vTimer,g_snes->dbgIrqLatches,g_snes->dbgIrqMissed,g_snes->dbgIrqOvershot,g_ram[0x1ec7]);
        fprintf(stderr,"[nhl98] SPC pc=%04X A=%02X X=%02X Y=%02X clock=%llu q=%u timer=%u,%u,%u\n",g_snes->apu->spc->pc,g_snes->apu->spc->a,g_snes->apu->spc->x,g_snes->apu->spc->y,(unsigned long long)g_snes->apu->portClock,apu_portQueueDepth(g_snes->apu),g_snes->apu->timer[0].enabled,g_snes->apu->timer[1].enabled,g_snes->apu->timer[2].enabled);
        fprintf(stderr,"[nhl98] DSP endx=%02X flg=%02X voices=%02X gains=",g_snes->apu->dsp->ram[0x7c],g_snes->apu->dsp->ram[0x6c],g_snes->apu->ram[0x1a]);
        for(int i=0;i<8;i++)fprintf(stderr,"%04X/%04X/%u ",g_snes->apu->dsp->channel[i].gain,g_snes->apu->dsp->channel[i].decodeOffset,g_snes->apu->dsp->channel[i].previousFlags);
        fprintf(stderr,"\n");
        if (getenv("NHL98_APU_DUMP")) {
            FILE *f=fopen(getenv("NHL98_APU_DUMP"),"wb");
            if(f){fwrite(g_snes->apu->ram,1,65536,f);fclose(f);}
        }
    }
}

void GameDrawPpuFrame(void)
{
    snes_beam_frame_driver_draw_ppu_frame();
}

void GameSessionReset(void)
{
    /* Rematch / soft-return: clear anything that must not survive a new
     * session. recomp-ai-rules/NETPLAY.md §3 — sticky state that "has always
     * been fine" is the usual desync culprit, because single-player never
     * re-enters the boot path twice in one process. */
    snes_beam_frame_driver_reset();
    diagnostic_frame = 0;
}

static void AchievementStateLoaded(uint32 version) {
    snes_beam_frame_driver_state_loaded(version);
    Nhl98AchievementsStateLoaded();
}

const RtlGameInfo kGameInfo = {
    .title = "nhl98",
    .initialize = NULL,
    .run_frame = &GameRunOneFrame,
    .draw_ppu_frame = &GameDrawPpuFrame,
    .save_name_prefix = "save",
    .session_reset = &GameSessionReset,
    .hardware_reset = &GameSessionReset,
    .state_save_extra = &snes_beam_frame_driver_state_save,
    .state_load_extra = &snes_beam_frame_driver_state_load,
    .on_state_loaded = &AchievementStateLoaded,
    .snapshot_guard_identity = &snes_beam_frame_driver_state_identity,
    .snapshot_preflight = &snes_beam_frame_driver_state_preflight,
};
