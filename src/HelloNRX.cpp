#include "stdafx.h"

// Выводит сообщение в консоль
void helloNrxCmd()
{
  acutPrintf(L"\nHello, NRX!\n");
}

#ifdef HELLONRX_MODULE
#if defined(_MSC_VER)
#define DLLIMPEXP __declspec(dllexport)
#else
#define DLLIMPEXP __attribute__((visibility("default")))
#endif
#else
#define DLLIMPEXP
#endif

// Точка входа в программу
extern "C" DLLIMPEXP AcRx::AppRetCode
acrxEntryPoint(AcRx::AppMsgCode msg, void* appId) 
{
  switch (msg) 
  {
  case AcRx::kInitAppMsg:
    acrxDynamicLinker->unlockApplication(appId);
    acrxDynamicLinker->registerAppMDIAware(appId);

    // Регистрация группы команд и новой команды
    acedRegCmds->addCommand(L"HELLONRX_GROUP",
                            L"_HELLONRX",
                            L"HELLONRX",
                            ACRX_CMD_TRANSPARENT,
                            helloNrxCmd);
    break;

  case AcRx::kUnloadAppMsg:
    // Удаление группы команд
    acedRegCmds->removeGroup(L"HELLONRX_GROUP");
    break;
  }

  return AcRx::kRetOK;
}
