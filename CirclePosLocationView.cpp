#include "stdafx.h"
#include "CirclePosLocation.h"
#include "CirclePosLocationDoc.h"
#include "CirclePosLocationView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

IMPLEMENT_DYNCREATE(CCirclePosLocationView, CView)

BEGIN_MESSAGE_MAP(CCirclePosLocationView, CView)
    ON_COMMAND(ID_FILE_OPEN_IMAGE, &CCirclePosLocationView::OnFileOpenImage)
    ON_COMMAND(ID_FILE_FIND_CIRCLE, &CCirclePosLocationView::OnFileFindCircle)
    ON_WM_SIZE()
    ON_WM_HSCROLL()
END_MESSAGE_MAP()

CCirclePosLocationView::CCirclePosLocationView()
    : m_hasImage(false), m_threshold(128), m_hasCircle(false)
{
}

BOOL CCirclePosLocationView::PreCreateWindow(CREATESTRUCT& cs)
{
    return CView::PreCreateWindow(cs);
}

void CCirclePosLocationView::OnInitialUpdate()
{
    CView::OnInitialUpdate();
    m_thresholdSlider.Create(WS_CHILD | WS_VISIBLE | SBS_HORZ, CRect(0, 0, 200, 24), this, 1);
    m_thresholdSlider.SetRange(0, 255);
    m_thresholdSlider.SetPos(m_threshold);
    m_thresholdEdit.Create(WS_CHILD | WS_VISIBLE | WS_BORDER | ES_NUMBER, CRect(0, 0, 60, 24), this, 2);
    CString text;
    text.Format(_T("%d"), m_threshold);
    m_thresholdEdit.SetWindowText(text);
    UpdateLayout();
}

void CCirclePosLocationView::OnDraw(CDC* pDC)
{
    CCirclePosLocationDoc* pDoc = GetDocument();
    ASSERT_VALID(pDoc);
    if (!m_hasImage)
    {
        pDC->TextOutW(10, 10, _T("打开一幅BMP图像以开始"));
        return;
    }

    CRect client;
    GetClientRect(&client);
    CRect drawRect = GetImageDrawRect(client);
    CenteredDraw(pDC, drawRect);

    if (m_hasCircle)
    {
        CPen pen(PS_SOLID, 2, RGB(255, 0, 0));
        CPen* oldPen = pDC->SelectObject(&pen);

        const int x = static_cast<int>(m_foundCircle[0]);
        const int y = static_cast<int>(m_foundCircle[1]);
        const int r = static_cast<int>(m_foundCircle[2]);

        pDC->Ellipse(drawRect.left + x - r, drawRect.top + y - r,
                     drawRect.left + x + r, drawRect.top + y + r);
        pDC->MoveTo(drawRect.left + x, drawRect.top + y - r);
        pDC->LineTo(drawRect.left + x, drawRect.top + y + r);
        pDC->MoveTo(drawRect.left + x - r, drawRect.top + y);
        pDC->LineTo(drawRect.left + x + r, drawRect.top + y);

        CString label;
        label.Format(_T("(%d, %d, %d)"), x, y, r);
        pDC->SetTextColor(RGB(255, 0, 0));
        pDC->TextOut(drawRect.left + x - r, drawRect.top + y - r - 20, label);
        pDC->SelectObject(oldPen);
    }
}

void CCirclePosLocationView::CenteredDraw(CDC* pDC, const CRect& targetRect)
{
    CRect imgRect(0, 0, m_thresholdImage.GetWidth(), m_thresholdImage.GetHeight());
    m_thresholdImage.Draw(pDC->m_hDC, targetRect.left, targetRect.top,
                         targetRect.Width(), targetRect.Height(),
                         0, 0, imgRect.Width(), imgRect.Height());
}

CRect CCirclePosLocationView::GetImageDrawRect(const CRect& clientRect) const
{
    const int controlHeight = 32;
    CRect available = clientRect;
    available.bottom -= (controlHeight + 8);

    int imgW = m_thresholdImage.GetWidth();
    int imgH = m_thresholdImage.GetHeight();

    double scaleX = static_cast<double>(available.Width()) / static_cast<double>(imgW);
    double scaleY = static_cast<double>(available.Height()) / static_cast<double>(imgH);
    double scale = min(scaleX, scaleY);
    int drawW = static_cast<int>(imgW * scale);
    int drawH = static_cast<int>(imgH * scale);

    int offsetX = (available.Width() - drawW) / 2;
    int offsetY = (available.Height() - drawH) / 2;

    return CRect(available.left + offsetX, available.top + offsetY,
                 available.left + offsetX + drawW, available.top + offsetY + drawH);
}

void CCirclePosLocationView::UpdateLayout()
{
    if (!::IsWindow(m_thresholdSlider.GetSafeHwnd()))
        return;
    CRect client;
    GetClientRect(&client);
    const int margin = 10;
    const int sliderHeight = 24;
    const int editWidth = 60;

    int sliderWidth = client.Width() - (3 * margin + editWidth);
    int sliderLeft = margin;
    int sliderTop = client.bottom - sliderHeight - margin;
    m_thresholdSlider.MoveWindow(sliderLeft, sliderTop, sliderWidth, sliderHeight);
    m_thresholdEdit.MoveWindow(sliderLeft + sliderWidth + margin, sliderTop, editWidth, sliderHeight);
}

void CCirclePosLocationView::OnSize(UINT nType, int cx, int cy)
{
    CView::OnSize(nType, cx, cy);
    UpdateLayout();
    Invalidate();
}

void CCirclePosLocationView::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
    if (pScrollBar && pScrollBar->GetSafeHwnd() == m_thresholdSlider.GetSafeHwnd())
    {
        int pos = m_thresholdSlider.GetPos();
        switch (nSBCode)
        {
        case SB_THUMBPOSITION:
        case SB_THUMBTRACK:
            pos = nPos;
            break;
        case SB_LINELEFT:
            pos = max(pos - 1, 0);
            break;
        case SB_LINERIGHT:
            pos = min(pos + 1, 255);
            break;
        case SB_PAGELEFT:
            pos = max(pos - 10, 0);
            break;
        case SB_PAGERIGHT:
            pos = min(pos + 10, 255);
            break;
        default:
            break;
        }
        m_thresholdSlider.SetPos(pos);
        m_threshold = pos;
        CString text;
        text.Format(_T("%d"), pos);
        m_thresholdEdit.SetWindowText(text);
        if (m_hasImage)
        {
            UpdateThresholdedImage();
            Invalidate();
        }
    }
    CView::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CCirclePosLocationView::OnFileOpenImage()
{
    CFileDialog dlg(TRUE, _T("bmp"), nullptr, OFN_FILEMUSTEXIST, _T("BMP Files (*.bmp)|*.bmp||"));
    if (dlg.DoModal() == IDOK)
    {
        m_originalImage.Destroy();
        HRESULT hr = m_originalImage.Load(dlg.GetPathName());
        if (FAILED(hr))
        {
            AfxMessageBox(_T("无法打开所选图像。"));
            return;
        }

        if (m_originalImage.GetBPP() != 32)
        {
            CImage converted;
            converted.Create(m_originalImage.GetWidth(), m_originalImage.GetHeight(), 32);
            m_originalImage.Draw(converted.GetDC(), 0, 0);
            converted.ReleaseDC();
            m_originalImage.Destroy();
            m_originalImage.Attach(converted.Detach());
        }

        m_thresholdImage.Destroy();
        m_thresholdImage.Create(m_originalImage.GetWidth(), m_originalImage.GetHeight(), 32);
        m_hasImage = true;
        m_hasCircle = false;
        m_thresholdSlider.SetPos(m_threshold);
        CString text;
        text.Format(_T("%d"), m_threshold);
        m_thresholdEdit.SetWindowText(text);
        UpdateThresholdedImage();
        Invalidate();
    }
}

cv::Mat CCirclePosLocationView::ConvertCImageToMat(const CImage& image) const
{
    cv::Mat mat(image.GetHeight(), image.GetWidth(), CV_8UC4, const_cast<BYTE*>(image.GetBits()), image.GetPitch());
    cv::Mat matRGB;
    cv::cvtColor(mat, matRGB, cv::COLOR_BGRA2BGR);
    return matRGB;
}

void CCirclePosLocationView::UpdateThresholdedImage()
{
    m_thresholdImage.Destroy();
    m_thresholdImage.Create(m_originalImage.GetWidth(), m_originalImage.GetHeight(), 32);

    for (int y = 0; y < m_originalImage.GetHeight(); ++y)
    {
        BYTE* src = static_cast<BYTE*>(m_originalImage.GetPixelAddress(0, y));
        BYTE* dst = static_cast<BYTE*>(m_thresholdImage.GetPixelAddress(0, y));
        for (int x = 0; x < m_originalImage.GetWidth(); ++x)
        {
            BYTE b = *src++; BYTE g = *src++; BYTE r = *src++; BYTE a = *src++;
            BYTE gray = static_cast<BYTE>((r + g + b) / 3);
            if (gray < m_threshold)
            {
                *dst++ = b; *dst++ = g; *dst++ = r; *dst++ = a;
            }
            else
            {
                *dst++ = 255; *dst++ = 255; *dst++ = 255; *dst++ = 255;
            }
        }
    }
}

void CCirclePosLocationView::OnFileFindCircle()
{
    if (!m_hasImage)
    {
        AfxMessageBox(_T("请先打开一幅图像。"));
        return;
    }

    cv::Mat mat = ConvertCImageToMat(m_thresholdImage);
    cv::Mat gray;
    cv::cvtColor(mat, gray, cv::COLOR_BGR2GRAY);
    cv::GaussianBlur(gray, gray, cv::Size(9, 9), 2, 2);

    std::vector<cv::Vec3f> circles;
    cv::HoughCircles(gray, circles, cv::HOUGH_GRADIENT, 1, gray.rows / 8, 200, 20, 5, 0);

    if (!circles.empty())
    {
        m_foundCircle = circles.front();
        m_hasCircle = true;
        Invalidate();
    }
    else
    {
        m_hasCircle = false;
        AfxMessageBox(_T("未找到圆斑"));
    }
}

#ifdef _DEBUG
void CCirclePosLocationView::AssertValid() const
{
    CView::AssertValid();
}

void CCirclePosLocationView::Dump(CDumpContext& dc) const
{
    CView::Dump(dc);
}

CCirclePosLocationDoc* CCirclePosLocationView::GetDocument() const
{
   return reinterpret_cast<CCirclePosLocationDoc*>(m_pDocument);
}
#endif

