#ifndef GFX_UI_WIDGET_H
#define GFX_UI_WIDGET_H

#include <TFT_eSPI.h>
#include "Config.h"
#include "Types.h"
#include "Event.h"

class Widget {
public:
    // layout properties (flat, no .style)
    FlexDirection  direction    = FlexDirection::Row;
    JustifyContent justify      = JustifyContent::Start;
    AlignItems     align        = AlignItems::Start;
    int16_t        gap          = 0;
    EdgeInsets     padding;
    EdgeInsets     margin;
    int16_t        borderRadius = 0;
    int16_t        width        = 0;
    int16_t        height       = 0;
    uint8_t        flexGrow     = 0;

    bool focusable = false;
    void (*onFocus)(Widget &self)  = nullptr;
    void (*onBlur)(Widget &self)   = nullptr;

    Widget() : _dirty(true), _layoutDirty(true), _childCount(0), _parent(nullptr) {}
    virtual ~Widget() {}
    virtual void onEvent(const Event &) {}

    void addChild(Widget *child) {
        if (_childCount < GFX_UI_MAX_CHILDREN) {
            _children[_childCount++] = child;
            child->_parent = this;
            _layoutDirty = true;
        }
    }

    void setDirty() {
        _dirty = true;
        _layoutDirty = true;
        if (_parent) _parent->setDirty();
    }

    bool isDirty() const { return _dirty; }

    virtual int16_t measureWidth(TFT_eSPI &tft) {
        int16_t inner = 0;
        for (uint8_t i = 0; i < _childCount; i++) {
            int16_t cw = _children[i]->measureWidth(tft)
                       + _children[i]->margin.left
                       + _children[i]->margin.right;
            if (direction == FlexDirection::Row) inner += cw + (i > 0 ? gap : 0);
            else                                 inner  = cw > inner ? cw : inner;
        }
        return padding.left + inner + padding.right;
    }

    virtual int16_t measureHeight(TFT_eSPI &tft) {
        int16_t inner = 0;
        for (uint8_t i = 0; i < _childCount; i++) {
            int16_t ch = _children[i]->measureHeight(tft)
                       + _children[i]->margin.top
                       + _children[i]->margin.bottom;
            if (direction == FlexDirection::Column) inner += ch + (i > 0 ? gap : 0);
            else                                    inner  = ch > inner ? ch : inner;
        }
        return padding.top + inner + padding.bottom;
    }

    void layout(const Rect &parentContent, TFT_eSPI &tft) {
        // skip layout if not dirty
        if (!_layoutDirty) return;

        _rect.x = parentContent.x + margin.left;
        _rect.y = parentContent.y + margin.top;
        _rect.w = width  > 0 ? width  : measureWidth(tft);
        _rect.h = height > 0 ? height : measureHeight(tft);

        Rect content(
            _rect.x + padding.left,
            _rect.y + padding.top,
            _rect.w - padding.left - padding.right,
            _rect.h - padding.top  - padding.bottom
        );
        _layoutChildren(content, tft);
        _layoutDirty = false;
    }

    void render(TFT_eSPI &tft) {
        if (!_dirty) return;
        draw(tft);
        for (uint8_t i = 0; i < _childCount; i++)
            _children[i]->render(tft);
        _dirty = false;
    }

    // render with dirty rect tracking
    void render(TFT_eSPI &tft, Rect &dirtyRect) {
        if (!_dirty) return;

        // expand dirty rect to include this widget
        if (_rect.x < dirtyRect.x) dirtyRect.x = _rect.x;
        if (_rect.y < dirtyRect.y) dirtyRect.y = _rect.y;
        int16_t right = _rect.x + _rect.w;
        int16_t bottom = _rect.y + _rect.h;
        if (right > dirtyRect.x + dirtyRect.w) dirtyRect.w = right - dirtyRect.x;
        if (bottom > dirtyRect.y + dirtyRect.h) dirtyRect.h = bottom - dirtyRect.y;

        draw(tft);
        for (uint8_t i = 0; i < _childCount; i++)
            _children[i]->render(tft, dirtyRect);
        _dirty = false;
    }

    // render with clip rect (for ScrollView)
    void renderClipped(TFT_eSPI &tft, const Rect &clipRect, int16_t offsetX = 0, int16_t offsetY = 0) {
        if (!_dirty) return;

        // apply offset
        Rect origRect = _rect;
        _rect.x += offsetX;
        _rect.y += offsetY;

        // check if visible
        if (_rect.x + _rect.w > clipRect.x && _rect.x < clipRect.x + clipRect.w &&
            _rect.y + _rect.h > clipRect.y && _rect.y < clipRect.y + clipRect.h) {
            draw(tft);
        }

        // render children
        for (uint8_t i = 0; i < _childCount; i++)
            _children[i]->renderClipped(tft, clipRect, offsetX, offsetY);

        // restore rect
        _rect = origRect;
        _dirty = false;
    }

    const Rect &rect() const { return _rect; }

    // for benchmark access
    uint8_t  _childCount;
    Widget  *_children[GFX_UI_MAX_CHILDREN];

public:
    Rect _rect;

    virtual void draw(TFT_eSPI &tft) = 0;

private:
    void _layoutChildren(const Rect &content, TFT_eSPI &tft) {
        if (_childCount == 0) return;

        bool isRow = direction == FlexDirection::Row;

        int16_t totalFixed = gap * (_childCount - 1);
        uint8_t growCount  = 0;

        for (uint8_t i = 0; i < _childCount; i++) {
            Widget *child = _children[i];
            if (child->flexGrow > 0) {
                growCount++;
            } else {
                int16_t sz = isRow
                    ? (child->width  > 0 ? child->width  : child->measureWidth(tft))  + child->margin.left + child->margin.right
                    : (child->height > 0 ? child->height : child->measureHeight(tft)) + child->margin.top  + child->margin.bottom;
                totalFixed += sz;
            }
        }

        int16_t available = (isRow ? content.w : content.h) - totalFixed;
        int16_t growSize  = growCount > 0 ? available / growCount : 0;

        int16_t totalUsed    = totalFixed + growSize * growCount;
        int16_t remaining    = (isRow ? content.w : content.h) - totalUsed;
        int16_t offset       = 0, spaceBetween = 0, spaceAround = 0;

        switch (justify) {
            case JustifyContent::Center:       offset       = remaining / 2; break;
            case JustifyContent::End:          offset       = remaining;     break;
            case JustifyContent::SpaceBetween: spaceBetween = _childCount > 1 ? remaining / (_childCount - 1) : 0; break;
            case JustifyContent::SpaceAround:  spaceAround  = remaining / _childCount; offset = spaceAround / 2; break;
            default: break;
        }

        int16_t cursor = (isRow ? content.x : content.y) + offset;

        for (uint8_t i = 0; i < _childCount; i++) {
            Widget *child = _children[i];

            int16_t mainSize;
            if (child->flexGrow > 0) {
                mainSize = growSize - (isRow ? child->margin.left + child->margin.right
                                             : child->margin.top  + child->margin.bottom);
            } else {
                mainSize = isRow
                    ? (child->width  > 0 ? child->width  : child->measureWidth(tft))
                    : (child->height > 0 ? child->height : child->measureHeight(tft));
            }

            int16_t crossSize, crossPos;
            if (isRow) {
                int16_t measured = child->height > 0 ? child->height : child->measureHeight(tft);
                int16_t avail    = content.h - child->margin.top - child->margin.bottom;
                switch (align) {
                    case AlignItems::Stretch: crossSize = avail;    crossPos = content.y + child->margin.top; break;
                    case AlignItems::Center:  crossSize = measured; crossPos = content.y + child->margin.top + (avail - measured) / 2; break;
                    case AlignItems::End:     crossSize = measured; crossPos = content.y + content.h - child->margin.bottom - measured; break;
                    default:                  crossSize = measured; crossPos = content.y + child->margin.top; break;
                }
            } else {
                int16_t measured = child->width > 0 ? child->width : child->measureWidth(tft);
                int16_t avail    = content.w - child->margin.left - child->margin.right;
                switch (align) {
                    case AlignItems::Stretch: crossSize = avail;    crossPos = content.x + child->margin.left; break;
                    case AlignItems::Center:  crossSize = measured; crossPos = content.x + child->margin.left + (avail - measured) / 2; break;
                    case AlignItems::End:     crossSize = measured; crossPos = content.x + content.w - child->margin.right - measured; break;
                    default:                  crossSize = measured; crossPos = content.x + child->margin.left; break;
                }
            }

            child->_rect = isRow
                ? Rect(cursor + child->margin.left, crossPos, mainSize, crossSize)
                : Rect(crossPos, cursor + child->margin.top, crossSize, mainSize);

            Rect childContent(
                child->_rect.x + child->padding.left,
                child->_rect.y + child->padding.top,
                child->_rect.w - child->padding.left - child->padding.right,
                child->_rect.h - child->padding.top  - child->padding.bottom
            );
            child->_layoutChildren(childContent, tft);

            cursor += (isRow ? mainSize + child->margin.left + child->margin.right
                             : mainSize + child->margin.top  + child->margin.bottom)
                    + gap + spaceBetween + spaceAround;
        }
    }

    bool     _dirty;
    bool     _layoutDirty;
    Widget  *_parent;
};

#endif
