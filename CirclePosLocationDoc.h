#pragma once
#include "CirclePosLocation.h"

class CCirclePosLocationDoc : public CDocument
{
protected:
    CCirclePosLocationDoc();
    DECLARE_DYNCREATE(CCirclePosLocationDoc)

public:
    virtual BOOL OnNewDocument();
    virtual void Serialize(CArchive& ar);

#ifdef _DEBUG
    virtual void AssertValid() const;
    virtual void Dump(CDumpContext& dc) const;
#endif

    DECLARE_MESSAGE_MAP()
};

