#include "graphicslayoutcontext.h"


std::vector<mssm::Event> GraphicsLayoutContext::events()
{
    return g.events();
}

Vec2d GraphicsLayoutContext::mouseDragStart(mssm::MouseButton button) const
{
    return g.mouseDragStart(button);
}

double GraphicsLayoutContext::maxDragDistance(mssm::MouseButton button) const
{
    return g.maxDragDistance(button);
}

Vec2d GraphicsLayoutContext::mousePos() const
{
    return g.mousePos();
}

const FontInfo &GraphicsLayoutContext::defaultFont() const
{
    return defaultSizeAndFace;
}

void GraphicsLayoutContext::setCursor(mssm::CoreWindowCursor cursor)
{
    this->cursor = cursor;
}

mssm::CoreWindowCursor GraphicsLayoutContext::getCursor() const
{
    return cursor;
}

void GraphicsLayoutContext::debugMouse(const RectI &rect,
                                       MouseEventReason reason,
                                       const MouseEvt &evt)
{
    std::string reasonStr;
    std::string action;

    switch (reason) {
    case MouseEventReason::debug:
        reasonStr = "debug";
        break;
    case MouseEventReason::within:
        reasonStr = "within";
        break;
    case MouseEventReason::hoverOnly:
        reasonStr = "within";
        break;
    case MouseEventReason::containsGrab:
        reasonStr = "containsGrab";
        break;
    case MouseEventReason::isGrab:
        reasonStr = "isGrab";
        break;
    case MouseEventReason::exit:
        reasonStr = "exit";
        break;
    }

    switch (evt.action) {
    case MouseEvt::Action::enter:
        action = "enter";
        break;
    case MouseEvt::Action::scroll:
        action = "scroll";
        break;
    case MouseEvt::Action::none:
        action = "none";
        break;
    case MouseEvt::Action::move:
        action = "move";
        break;
    case MouseEvt::Action::drag:
        action = "drag";
        break;
    case MouseEvt::Action::press:
        action = "press";
        break;
    case MouseEvt::Action::release:
        action = "release";
        break;
    case MouseEvt::Action::exit:
        action = "exit";
        break;
    }

    g.cout << action << " " << reasonStr << std::endl;

    // mssm::Color border{mssm::WHITE};
    // mssm::Color fill{mssm::TRANS};

    // switch (reason) {
    // case MouseEventReason::debug:
    //     return;
    //     //border = PURPLE;
    //     break;
    // case MouseEventReason::within:
    //     border = GREEN;
    //     break;
    // case MouseEventReason::containsGrab:
    //     border = CYAN;
    //     break;
    // case MouseEventReason::isGrab:
    //     border = YELLOW;
    //     break;

    // }

    // drawRect(g, rect, border, fill);
}
