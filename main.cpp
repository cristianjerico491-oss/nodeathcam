// NoDeathCam - plugin AML untuk GTA SA Android
// Hook CCam::ProcessPedsDeadBaby() (kamera saat player mati).
// STATUS: belum diuji. Kalau kamera jadi aneh/freeze setelah mati,
// lihat catatan di bawah.

#include <mod/amlmod.h>
#include <mod/logger.h>

MYMODCFG(net.user.nodeathcam, No Death Cam, 1.0, Kamu)

static void* hGTASA = nullptr;

// CCam::ProcessPedsDeadBaby()  ->  mangled name:
static const char* SYM_DEADBABY = "_ZN4CCam19ProcessPedsDeadBabyEv";

DECL_HOOKv(CCam_ProcessPedsDeadBaby, void* self)
{
    // Versi 1: lewati total, tidak menjalankan deathcam.
    // Kalau kamera freeze saat mati, ganti dengan memanggil mode
    // kamera normal (mis. CCam::Process_FollowPed_SA) di sini.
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

    void* addr = aml->GetSym(hGTASA, SYM_DEADBABY);
    if (!addr)
    {
        logger->Error("Simbol %s tidak ketemu", SYM_DEADBABY);
        return;
    }

    HOOK(CCam_ProcessPedsDeadBaby, addr);
    logger->Info("NoDeathCam aktif");
}
