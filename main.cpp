// NoDeathCam - plugin AML untuk GTA SA Android
// Hook CCam::ProcessPedsDeadBaby() (kamera saat player mati).

#include <mod/amlmod.h>
#include <mod/logger.h>
#include <mod/config.h>

MYMODCFG(net.user.nodeathcam, No Death Cam, 1.0, Kamu)

static void* hGTASA = nullptr;

static const char* SYM_DEADBABY = "_ZN4CCam19ProcessPedsDeadBabyEv";

DECL_HOOKv(CCam_ProcessPedsDeadBaby, void* self)
{
    // Lewati deathcam. Kalau kamera aneh setelah mati,
    // ganti dengan memanggil kamera normal di sini.
    (void)self;
    return;
}

extern "C" void OnModLoad()
{
    logger->SetTag("NoDeathCam");

    hGTASA = aml->GetLibHandle("libGTASA.so");
    if (!hGTASA)
    {
        logger->Error("libGTASA.so tidak ditemukan");
        return;
    }

    uintptr_t addr = aml->GetSym(hGTASA, SYM_DEADBABY);
    if (!addr)
    {
        logger->Error("Simbol %s tidak ketemu", SYM_DEADBABY);
        return;
    }

    HOOK(CCam_ProcessPedsDeadBaby, addr);
    logger->Info("NoDeathCam aktif");
}
