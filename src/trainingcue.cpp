/*
 * This file is part of romHEX14.
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "trainingcue.h"
#include "uiwidgets.h"

#include <QEvent>
#include <QPainter>
#include <QRegion>
#include <QWidget>

namespace {

class TrainingCue final : public QWidget
{
public:
    explicit TrainingCue(QWidget *target) : QWidget(target)
    {
        setObjectName(QStringLiteral("trainingCue"));
        setAttribute(Qt::WA_TransparentForMouseEvents);
        setAttribute(Qt::WA_NoSystemBackground);
        setStyleSheet(QStringLiteral("QWidget#trainingCue { background: transparent; border: none; }"));
        setFocusPolicy(Qt::NoFocus);
        target->installEventFilter(this);
        setGeometry(target->rect());
        show();
        raise();
        connect(&AppConfig::instance(), &AppConfig::colorsChanged, this, [this] { update(); });
    }

protected:
    bool eventFilter(QObject *watched, QEvent *event) override
    {
        if (watched == parentWidget() && event->type() == QEvent::Resize)
            setGeometry(parentWidget()->rect());
        return QWidget::eventFilter(watched, event);
    }

    void resizeEvent(QResizeEvent *) override
    {
        // The application-wide QWidget background must never obscure the target.
        setMask(QRegion(rect()).subtracted(QRegion(rect().adjusted(7, 7, -7, -7))));
    }

    void paintEvent(QPaintEvent *) override
    {
        const QRectF outline = QRectF(rect()).adjusted(2, 2, -2, -2);
        if (outline.isEmpty())
            return;
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setPen(QPen(QColor(Theme::resolveStyleSheet(QStringLiteral("${uiWarning}"))), 2));
        painter.drawRoundedRect(outline, 5, 5);
    }
};

} // namespace

QWidget *Training::highlight(QWidget *target)
{
    return target ? new TrainingCue(target) : nullptr;
}
