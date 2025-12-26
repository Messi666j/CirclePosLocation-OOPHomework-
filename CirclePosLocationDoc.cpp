#include "stdafx.h"
#include "CirclePosLocation.h"
#include "CirclePosLocationDoc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

IMPLEMENT_DYNCREATE(CCirclePosLocationDoc, CDocument)

BEGIN_MESSAGE_MAP(CCirclePosLocationDoc, CDocument)
END_MESSAGE_MAP()

CCirclePosLocationDoc::CCirclePosLocationDoc() {}

BOOL CCirclePosLocationDoc::OnNewDocument()
{
    if (!CDocument::OnNewDocument())
        return FALSE;
    return TRUE;
}

void CCirclePosLocationDoc::Serialize(CArchive& ar)
{
    if (ar.IsStoring())
    {
    }
    else
    {
    }
}

#ifdef _DEBUG
void CCirclePosLocationDoc::AssertValid() const
{
    CDocument::AssertValid();
}

void CCirclePosLocationDoc::Dump(CDumpContext& dc) const
{
    CDocument::Dump(dc);
}
#endif

