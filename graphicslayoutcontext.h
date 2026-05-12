#ifndef GRAPHICSLAYOUTCONTEXT_H
#define GRAPHICSLAYOUTCONTEXT_H

#define FMT_HEADER_ONLY

#include "graphics.h"

//#include "layouthelper.h"
#include "layoutmanager.h"

class GraphicsLayoutContext : public LayoutContext
{
public:
    mssm::Graphics &g;

private:

    //bool hoverUsed{false};
    FontInfo defaultSizeAndFace;
    mssm::CoreWindowCursor cursor{mssm::CoreWindowCursor::arrow};

public:
    GraphicsLayoutContext(mssm::Graphics &g, const FontInfo &defaultSizeAndFace)
        : g{g}
        , defaultSizeAndFace{defaultSizeAndFace}
    {}
    void textExtents(const FontInfo &sizeAndFace,
                     const std::string &str,
                     TextExtents &extents) override
    {
        g.textExtents(sizeAndFace, str, extents);
    }
    double textWidth(const FontInfo &sizeAndFace, const std::string &str) override
    {
        return g.textWidth(sizeAndFace, str);
    }
    std::vector<double> getCharacterXOffsets(const FontInfo &sizeAndFace,
                                             double startX,
                                             const std::string &text) override
    {
        return g.getCharacterXOffsets(sizeAndFace, startX, text);
    }



    const FontInfo &defaultFont() const override;

    void setCursor(mssm::CoreWindowCursor cursor) override;
    mssm::CoreWindowCursor getCursor() const override;

    void debugMouse(const RectI &rect, MouseEventReason reason, const MouseEvt &evt) override;

    // LayoutContext interface

    // LayoutContext interface
public:
    std::vector<mssm::Event> events() override;
    Vec2d mouseDragStart(mssm::MouseButton button) const override;
    double maxDragDistance(mssm::MouseButton button) const override;
    Vec2d mousePos() const override;
};


#endif // GRAPHICSLAYOUTCONTEXT_H
