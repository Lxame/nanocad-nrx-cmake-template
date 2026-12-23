#include "stdafx.h"

#ifdef NRX_USE_QT
#include "hostQtUi.h"
#include "QNcPalette.h"
#include "HelloQtChild.h"
#include "MyFirstDialog.h"
#endif

// Выводит сообщение в консоль
void helloNrxCmd()
{
  acutPrintf(L"\nHello, NRX!\n");
}

#ifdef NRX_USE_QT
namespace
{
  QNcPaletteSet* g_pNcPalSet = nullptr;
  QNcPaletteWidget* g_pNcPalWidget = nullptr;

  void showModalQtDialog(HWND parent)
  {
    QWinWidget win(parent);
    win.showCentered();
    QMessageBox::about(&win, "NRXTemplate", "Hello, Qt in nanoCAD!");
  }

  void helloQtModalDlgCmd()
  {
    acutPrintf(L"\nHello, Qt in nanoCAD!\n");
    showModalQtDialog(ndsw_ncadMainWnd());
  }

  void callMyFirstDialogCmd()
  {
    QWinWidget win(ndsw_ncadMainWnd());
    win.showCentered();

    MyFirstQNcDialog dialog(&win, "MyFirstDialog");
    dialog.exec();
  }

  void helloQtPaletteCmd()
  {
    if (!g_pNcPalSet)
    {
      g_pNcPalSet = new QNcPaletteSet();
      g_pNcPalSet->create(
        L"Test Qt Palette Set",
        QRect(30, 50, 270, 300),
        QNcPaletteSetStyle::Snap | QNcPaletteSetStyle::PropertiesMenu |
          QNcPaletteSetStyle::AutoRollup | QNcPaletteSetStyle::CloseButton);
      g_pNcPalSet->enableDocking(QNcPaletteSetAlign::Any);
      g_pNcPalSet->restoreControlBar();

      g_pNcPalWidget = new QNcPaletteWidget();
      g_pNcPalWidget->create(L"Test Qt Palette", g_pNcPalSet);

      auto* pChild = new HelloQtChild(g_pNcPalWidget->paletteWidget());
      auto* vbox = new QVBoxLayout(g_pNcPalWidget->paletteWidget());
      vbox->setSpacing(0);
      vbox->setContentsMargins(0, 0, 0, 0);
      vbox->addWidget(pChild);
      vbox->addStretch();

      QObject::connect(pChild, &HelloQtChild::signal1, []() {
        showDialog("NRXTemplate", "Hello, Qt in nanoCAD!");
      });

      g_pNcPalWidget->paletteWidget()->setLayout(vbox);
      g_pNcPalWidget->showPalette(g_pNcPalSet);
    }
    else
    {
      g_pNcPalSet->show(!g_pNcPalSet->isVisible());
    }
  }

  void cleanupQtPalette()
  {
    if (g_pNcPalWidget)
    {
      g_pNcPalSet->removePalette(g_pNcPalWidget);
      delete g_pNcPalWidget;
      g_pNcPalWidget = nullptr;
    }
    if (g_pNcPalSet)
    {
      delete g_pNcPalSet;
      g_pNcPalSet = nullptr;
    }
  }
}
#endif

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

#ifdef NRX_USE_QT
    acedRegCmds->addCommand(L"HELLONRX_GROUP",
                            L"_HELLOQTMODALDLG",
                            L"HELLOQTMODALDLG",
                            ACRX_CMD_TRANSPARENT,
                            helloQtModalDlgCmd);
    acedRegCmds->addCommand(L"HELLONRX_GROUP",
                            L"_HELLOQTPALETTE",
                            L"HELLOQTPALETTE",
                            ACRX_CMD_TRANSPARENT,
                            helloQtPaletteCmd);
    acedRegCmds->addCommand(L"HELLONRX_GROUP",
                            L"_QCALLMYFIRSTDIALOG",
                            L"QCALLMYFIRSTDIALOG",
                            ACRX_CMD_TRANSPARENT,
                            callMyFirstDialogCmd);
#endif
    break;

  case AcRx::kUnloadAppMsg:
    // Удаление группы команд
    acedRegCmds->removeGroup(L"HELLONRX_GROUP");
#ifdef NRX_USE_QT
    cleanupQtPalette();
#endif
    break;
  }

  return AcRx::kRetOK;
}
