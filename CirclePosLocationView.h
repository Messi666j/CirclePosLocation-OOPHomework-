#pragma once
#include "CirclePosLocation.h"
#include <opencv2/opencv.hpp>

class CCirclePosLocationView : public CView
{
protected:
    CCirclePosLocationView();
    DECLARE_DYNCREATE(CCirclePosLocationView)

public:
    CCirclePosLocationDoc* GetDocument() const;

protected:
    CImage m_originalImage;
    CImage m_thresholdImage;
    bool m_hasImage;
    int m_threshold;
    CScrollBar m_thresholdSlider;
    CEdit m_thresholdEdit;
    cv::Vec3f m_foundCircle;
    bool m_hasCircle;

protected:
    void UpdateThresholdedImage();
    void CenteredDraw(CDC* pDC, const CRect& targetRect);
    CRect GetImageDrawRect(const CRect& clientRect) const;
    void UpdateLayout();
    cv::Mat ConvertCImageToMat(const CImage& image) const;

public:
    virtual void OnDraw(CDC* pDC);
    virtual void OnInitialUpdate();
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);

protected:
    afx_msg void OnFileOpenImage();
    afx_msg void OnFileFindCircle();
    afx_msg void OnSize(UINT nType, int cx, int cy);
    afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);

    DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG  // debug version in CirclePosLocationView.cpp
inline CCirclePosLocationDoc* CCirclePosLocationView::GetDocument() const
   { return reinterpret_cast<CCirclePosLocationDoc*>(m_pDocument); }
#endif

