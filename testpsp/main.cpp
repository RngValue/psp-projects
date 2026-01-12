#include <pspkernel.h>
#include <pspdebug.h>
#include <pspdisplay.h>

#include <pspctrl.h>

#include <iostream>
#include <vector>
#include <string>

#define printf pspDebugScreenPrintf

// PSP_MODULE_INFO is required
PSP_MODULE_INFO("Hello World", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);

int done = 0;

int exit_callback(int arg1, int arg2, void *common) {
    sceKernelExitGame();
    done = 1;
    return 0;
}

int callback_thread(SceSize args, void *argp) {
    int cbid = sceKernelCreateCallback("Exit Callback", exit_callback, NULL);
    sceKernelRegisterExitCallback(cbid);
    sceKernelSleepThreadCB();
    return 0;
}

int setup_callbacks(void) {
    int thid = sceKernelCreateThread("update_thread", callback_thread, 0x11, 0xFA0, 0, 0);
    if(thid >= 0) sceKernelStartThread(thid, 0, 0);
    return thid;
}

int main(void)  {
    SceCtrlData pad;
    setup_callbacks();
    pspDebugScreenInit();
    
    std::vector<std::string> textLol;
    textLol.push_back("shit \n");
    textLol.push_back("fuck \n");

    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
    while(!done) {
        pspDebugScreenSetXY(0, 0);
        sceCtrlReadBufferPositive(&pad, 1);
        for (int i = 0; i < textLol.size(); ++i) printf(textLol[i].c_str());
        printf("HOly fucking shit it is worketh \n");
        printf("Ouch! \n");
        if (pad.Buttons != 0) {
            if (pad.Buttons & PSP_CTRL_CROSS) {
                printf("Ouch! \n");
            }
        }
        sceDisplayWaitVblankStart();
    }

    return 0;
}

