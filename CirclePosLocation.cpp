#include "stdafx.h"
#include "CirclePosLocation.h"
#include "MainFrm.h"
#include "CirclePosLocationDoc.h"
#include "CirclePosLocationView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

BEGIN_MESSAGE_MAP(CCirclePosLocationApp, CWinApp)
    ON_COMMAND(ID_APP_ABOUT, &CWinApp::OnAppAbout)
    ON_COMMAND(ID_FILE_NEW, &CWinApp::OnFileNew)
    ON_COMMAND(ID_FILE_OPEN, &CWinApp::OnFileOpen)
END_MESSAGE_MAP()

CCirclePosLocationApp theApp;

BOOL CCirclePosLocationApp::InitInstance()
{
    CWinApp::InitInstance();

    EnableTaskbarInteraction(FALSE);

    SetRegistryKey(_T("CirclePosLocation"));

    CSingleDocTemplate* pDocTemplate;
    pDocTemplate = new CSingleDocTemplate(
        IDR_MAINFRAME,
        RUNTIME_CLASS(CCirclePosLocationDoc),
        RUNTIME_CLASS(CMainFrame),       // main SDI frame window
        RUNTIME_CLASS(CCirclePosLocationView));
    if (!pDocTemplate)
        return FALSE;
    AddDocTemplate(pDocTemplate);

    CCommandLineInfo cmdInfo;
    ParseCommandLine(cmdInfo);

    if (!ProcessShellCommand(cmdInfo))
        return FALSE;

    m_pMainWnd->ShowWindow(SW_SHOW);
    m_pMainWnd->UpdateWindow();
    return TRUE;
}

