#include <mod/amlmod.h>
#include <mod/logger.h>
#include <stdio.h>
#include <string.h>

MYMOD(com.usuario.hudradar, HUD Radar, 0.0.1, usuario)

static bool GetPackageName(char* out, size_t size)
{
    FILE* f = fopen("/proc/self/cmdline", "r");
    if(!f) return false;
    size_t n = fread(out, 1, size - 1, f);
    fclose(f);
    out[n] = 0;
    return n > 0;
}

static void WriteStatus(uintptr_t pGame)
{
    char pkg[256];
    if(!GetPackageName(pkg, sizeof(pkg))) return;

    char path[512];
    snprintf(path, sizeof(path), "/sdcard/Android/data/%s/HudRadar_log.txt", pkg);

    FILE* f = fopen(path, "w");
    if(!f) return;
    fprintf(f, "HUD Radar cargado correctamente\n");
    fprintf(f, "Juego: %s\n", pkg);
    fprintf(f, "Bits del juego: %d\n", (int)(sizeof(void*) * 8));
    fprintf(f, "libGTASA.so encontrada: %s\n", pGame ? "si" : "no");
    fclose(f);
}

ON_MOD_PRELOAD()
{
    logger->SetTag("HudRadar");
}

ON_MOD_LOAD()
{
    uintptr_t pGame = aml->GetLib("libGTASA.so");
    logger->Info("HUD Radar cargado. libGTASA = %d", pGame ? 1 : 0);
    WriteStatus(pGame);
}
