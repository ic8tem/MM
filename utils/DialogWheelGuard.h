#pragma once
// IC8TEM edition, idea from VU2CPL (macOS port of MSHV): in the option windows
// the mouse wheel changes a number box or a drop-down list only after a click
// on it, so scrolling a page never changes a value by mistake. The main window
// and the working windows (Power and SWR, SSTV image editor) keep the wheel as
// it was.
#include <QAbstractSpinBox>
#include <QComboBox>
#include <QEvent>
#include <QObject>
#include <QWidget>

class DialogWheelGuard final : public QObject
{
public:
    using QObject::QObject;

protected:
    bool eventFilter(QObject *watched, QEvent *event) override
    {
        const QEvent::Type type = event->type();
        if (type != QEvent::Wheel && type != QEvent::Show) {
            return false;
        }
        QWidget *widget = qobject_cast<QWidget *>(watched);
        if (widget == nullptr ||
            (qobject_cast<QAbstractSpinBox *>(widget) == nullptr && qobject_cast<QComboBox *>(widget) == nullptr)) {
            return false;
        }
        const QWidget *window = widget->window();
        if (window == nullptr || !window->inherits("QDialog") ||
            window->inherits("PowerSwrWindow") || window->inherits("SstvImageEditorDialog")) {
            return false;
        }
        if (type == QEvent::Show) {
            // Without Qt::WheelFocus a passing wheel does not take the focus.
            if (widget->focusPolicy() == Qt::WheelFocus) {
                widget->setFocusPolicy(Qt::StrongFocus);
            }
            return false;
        }
        if (widget->hasFocus()) {
            return false;
        }
        event->ignore(); // the page under the box scrolls, the value stays
        return true;
    }
};
