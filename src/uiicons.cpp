/*
 * This file is part of romHEX14.
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "uiicons.h"
#include "appconfig.h"

#include <QPainter>
#include <QPainterPath>
#include <QPixmapCache>
#include <initializer_list>

namespace UI {

void paintIcon(QPainter &p, const QRectF &bounds, Glyph glyph, const QColor &ink)
{
    const qreal side = qMin(bounds.width(), bounds.height());
    if (side <= 0)
        return;
    p.save();
    p.setRenderHint(QPainter::Antialiasing);
    p.translate(bounds.center() - QPointF(side, side) / 2);
    p.scale(side / 24, side / 24);
    p.setPen(QPen(ink, side <= 16 ? 2.0 : 1.7, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.setBrush(Qt::NoBrush);

    const auto poly = [&](std::initializer_list<QPointF> points, bool close = false) {
        QPainterPath path(*points.begin());
        for (auto it = points.begin() + 1; it != points.end(); ++it)
            path.lineTo(*it);
        if (close)
            path.closeSubpath();
        p.drawPath(path);
    };
    const auto line = [&](qreal x1, qreal y1, qreal x2, qreal y2) {
        p.drawLine(QPointF(x1, y1), QPointF(x2, y2));
    };
    const auto box = [&](qreal x, qreal y, qreal width, qreal height, qreal radius = 1.5) {
        p.drawRoundedRect(QRectF(x, y, width, height), radius, radius);
    };
    const auto circle = [&](qreal x, qreal y, qreal radius) {
        p.drawEllipse(QPointF(x, y), radius, radius);
    };
    const auto dot = [&](qreal x, qreal y, qreal radius) {
        p.save();
        p.setPen(Qt::NoPen);
        p.setBrush(ink);
        circle(x, y, radius);
        p.restore();
    };
    const auto arrow = [&] {
        line(4, 12, 20, 12);
        poly({{14, 6}, {20, 12}, {14, 18}});
    };
    const auto rotateAtCenter = [&](qreal degrees) {
        p.translate(12, 12);
        p.rotate(degrees);
        p.translate(-12, -12);
    };
    const auto page = [&] {
        poly({{5, 3}, {14, 3}, {20, 9}, {20, 21}, {5, 21}}, true);
        poly({{14, 3}, {14, 9}, {20, 9}});
    };
    const auto disk = [&] {
        poly({{4, 3.5}, {17, 3.5}, {20.5, 7}, {20.5, 20.5}, {4, 20.5}}, true);
        poly({{8, 3.5}, {8, 9}, {16.5, 9}, {16.5, 3.5}});
        poly({{7.5, 20.5}, {7.5, 14}, {17, 14}, {17, 20.5}});
    };
    const auto check = [&] { poly({{7.5, 12}, {10.5, 15}, {16.5, 9}}); };
    const auto sparkle = [&] { poly({{12, 7}, {13.6, 10.4}, {17, 12}, {13.6, 13.6},
                                      {12, 17}, {10.4, 13.6}, {7, 12}, {10.4, 10.4}}, true); };
    const auto chip = [&] {
        box(6, 6, 12, 12, 2);
        for (int slot : {9, 15}) {
            line(slot, 3, slot, 6);
            line(slot, 18, slot, 21);
            line(3, slot, 6, slot);
            line(18, slot, 21, slot);
        }
    };

    switch (glyph) {
    case Glyph::Home:
        poly({{3, 11}, {12, 3.5}, {21, 11}});
        poly({{5.5, 9}, {5.5, 20}, {10, 20}, {10, 14}, {14, 14},
              {14, 20}, {18.5, 20}, {18.5, 9}});
        break;
    case Glyph::Document:
    case Glyph::NewFile:
    case Glyph::Snapshot:
        page();
        if (glyph == Glyph::NewFile) {
            line(9, 14, 16, 14);
            line(12.5, 10.5, 12.5, 17.5);
        } else if (glyph == Glyph::Snapshot) {
            circle(12.5, 14.5, 4);
            poly({{12.5, 12.4}, {12.5, 14.6}, {14.2, 15.6}});
        } else {
            line(8.5, 13, 16.5, 13);
            line(8.5, 16.5, 16.5, 16.5);
        }
        break;
    case Glyph::Folder:
        poly({{3, 19}, {3, 6}, {9, 6}, {11, 8}, {21, 8}, {21, 19}}, true);
        break;
    case Glyph::FolderOpen:
        poly({{3, 19}, {3, 6}, {9, 6}, {11, 8}, {20, 8}, {20, 11}});
        poly({{3, 19}, {6, 11}, {22, 11}, {19, 19}}, true);
        break;
    case Glyph::Library:
        box(3.5, 5, 17, 14);
        line(9, 5, 9, 19);
        line(12, 9, 17, 9);
        line(12, 13, 17, 13);
        break;
    case Glyph::Save:
        disk();
        break;
    case Glyph::Edit:
    case Glyph::SaveAs:
        if (glyph == Glyph::SaveAs) {
            p.save();
            p.translate(0, 1);
            p.scale(0.72, 0.72);
            disk();
            p.restore();
            poly({{11, 20.5}, {12.2, 16.3}, {19.2, 9.3}, {22, 12.1},
                  {15, 19.1}}, true);
            line(17.5, 11, 20.3, 13.8);
        } else {
            poly({{4, 20}, {5.4, 15.5}, {16.7, 4.2}, {19.8, 7.3}, {8.5, 18.6}}, true);
            line(14.8, 6.1, 17.9, 9.2);
        }
        break;
    case Glyph::Close:
        line(6, 6, 18, 18);
        line(18, 6, 6, 18);
        break;
    case Glyph::Import:
    case Glyph::Export: {
        const bool up = glyph == Glyph::Export;
        poly({{4, 15}, {4, 20}, {20, 20}, {20, 15}});
        line(12, 3.5, 12, 15);
        if (up) poly({{8, 7.5}, {12, 3.5}, {16, 7.5}});
        else poly({{8, 11}, {12, 15}, {16, 11}});
        line(7, 17, 17, 17);
        break;
    }
    case Glyph::Tile:
    case Glyph::Table:
        box(3.5, 4.5, 17, 15);
        if (glyph == Glyph::Tile) {
            line(12, 4.5, 12, 19.5);
            line(3.5, 12, 20.5, 12);
        } else {
            line(3.5, 9.5, 20.5, 9.5);
            line(3.5, 14.5, 20.5, 14.5);
            line(9, 4.5, 9, 19.5);
            line(15, 4.5, 15, 19.5);
        }
        break;
    case Glyph::Cascade:
        poly({{14.5, 19.5}, {4.5, 19.5}, {4.5, 8.5}, {8, 8.5}});
        box(8, 4.5, 12, 12);
        break;
    case Glyph::Previous:
    case Glyph::Next:
        if (glyph == Glyph::Previous)
            rotateAtCenter(180);
        poly({{8, 6}, {14, 12}, {8, 18}});
        line(4, 12, 14, 12);
        break;
    case Glyph::First:
    case Glyph::Last:
        if (glyph == Glyph::First)
            rotateAtCenter(180);
        line(20, 5.5, 20, 18.5);
        line(3, 12, 15.5, 12);
        poly({{11, 7.5}, {15.5, 12}, {11, 16.5}});
        break;
    case Glyph::ArrowLeft:
    case Glyph::ArrowUp:
    case Glyph::ArrowDown:
    case Glyph::ArrowRight:
        if (glyph == Glyph::ArrowLeft) rotateAtCenter(180);
        if (glyph == Glyph::ArrowUp) rotateAtCenter(-90);
        if (glyph == Glyph::ArrowDown) rotateAtCenter(90);
        arrow();
        break;
    case Glyph::ChevronLeft:
    case Glyph::ChevronRight:
    case Glyph::ChevronDown:
        if (glyph == Glyph::ChevronLeft) rotateAtCenter(180);
        if (glyph == Glyph::ChevronDown) rotateAtCenter(90);
        poly({{9, 5.5}, {15.5, 12}, {9, 18.5}});
        break;
    case Glyph::Sync:
    case Glyph::ArrowUpDown:
        if (glyph == Glyph::ArrowUpDown) rotateAtCenter(90);
        line(4.5, 8, 19.5, 8);
        line(4.5, 16, 19.5, 16);
        poly({{15.5, 4}, {19.5, 8}, {15.5, 12}});
        poly({{8.5, 12}, {4.5, 16}, {8.5, 20}});
        break;
    case Glyph::Optimize:
        poly({{6, 4}, {3.5, 4}, {3.5, 20}, {6, 20}});
        poly({{18, 4}, {20.5, 4}, {20.5, 20}, {18, 20}});
        line(8.5, 17, 8.5, 14);
        line(12, 17, 12, 10.5);
        line(15.5, 17, 15.5, 7);
        break;
    case Glyph::Assistant:
    case Glyph::Chip:
        chip();
        if (glyph == Glyph::Assistant) sparkle();
        else box(9.5, 9.5, 5, 5, 1);
        break;
    case Glyph::Ignore:
        circle(12, 12, 8);
        line(6.3, 17.7, 17.7, 6.3);
        break;
    case Glyph::Factor:
        line(5, 19, 19, 5);
        circle(7.5, 7.5, 2.5);
        circle(16.5, 16.5, 2.5);
        break;
    case Glyph::ResetFactor: {
        QPainterPath reset(QPointF(6, 13));
        reset.cubicTo(9, 4, 19.5, 4, 19.5, 13);
        p.drawPath(reset);
        poly({{4.5, 8}, {6, 13}, {11, 11.5}});
        line(5.5, 19, 19.5, 19);
        dot(12.5, 19, 1.6);
        break;
    }
    case Glyph::Heatmap:
        for (int row = 0; row < 3; ++row) {
            for (int column = 0; column < 3; ++column) {
                p.save();
                p.setPen(Qt::NoPen);
                p.setOpacity(p.opacity() * (0.52 + 0.12 * (row + column)));
                p.setBrush(ink);
                box(4 + column * 5.75, 4 + row * 5.75, 4.65, 4.65, 0.65);
                p.restore();
            }
        }
        break;
    case Glyph::Search:
        circle(10.5, 10.5, 5.8);
        line(14.8, 14.8, 20, 20);
        break;
    case Glyph::Settings:
        line(4, 6.5, 20, 6.5); box(8, 4, 1, 5, 0.4);
        line(4, 12, 20, 12); box(15, 9.5, 1, 5, 0.4);
        line(4, 17.5, 20, 17.5); box(10.5, 15, 1, 5, 0.4);
        break;
    case Glyph::Info:
    case Glyph::Help:
    case Glyph::CheckCircle:
    case Glyph::AlertCircle:
    case Glyph::Circle:
        circle(12, 12, 8.5);
        if (glyph == Glyph::CheckCircle) check();
        if (glyph == Glyph::Info) {
            dot(12, 8, 0.95);
            line(12, 11, 12, 16);
        } else if (glyph == Glyph::AlertCircle) {
            line(12, 7.3, 12, 12.8);
            dot(12, 16, 0.95);
        } else if (glyph == Glyph::Help) {
            QPainterPath question(QPointF(9.5, 8.8));
            question.cubicTo(9.6, 5.9, 15, 5.9, 15, 9.2);
            question.cubicTo(15, 11.2, 12, 11.2, 12, 13.1);
            p.drawPath(question);
            dot(12, 16.5, 0.95);
        }
        break;
    case Glyph::Book: {
        QPainterPath book(QPointF(12, 6));
        book.cubicTo(9, 4.3, 6, 4.2, 3.5, 5.3);
        book.lineTo(3.5, 18);
        book.cubicTo(6.5, 17, 9.5, 17, 12, 19);
        book.cubicTo(14.5, 17, 17.5, 17, 20.5, 18);
        book.lineTo(20.5, 5.3);
        book.cubicTo(18, 4.2, 15, 4.3, 12, 6);
        p.drawPath(book);
        line(12, 6, 12, 19);
        break;
    }
    case Glyph::Curve: {
        QPainterPath wave(QPointF(3.5, 16.5));
        wave.cubicTo(8, 16.5, 7.5, 7.5, 12, 7.5);
        wave.cubicTo(16.5, 7.5, 16, 16.5, 20.5, 16.5);
        p.drawPath(wave);
        dot(3.5, 16.5, 1.3);
        dot(12, 7.5, 1.3);
        dot(20.5, 16.5, 1.3);
        break;
    }
    case Glyph::Value:
        dot(12, 12, 4);
        break;
    case Glyph::Block:
        box(5, 5, 14, 14, 2);
        box(9, 9, 6, 6, 0.7);
        break;
    case Glyph::Clock:
    case Glyph::History:
        if (glyph == Glyph::Clock)
            circle(12, 12, 8.2);
        else {
            p.drawArc(QRectF(4, 4, 16, 16), 75 * 16, -282 * 16);
            poly({{3.5, 5}, {3.5, 10}, {8.5, 10}});
        }
        poly({{12, 7}, {12, 12}, {15, 14}});
        break;
    case Glyph::Original: {
        box(5.5, 4, 13, 16, 2);
        for (int y : {8, 12, 16}) {
            line(3, y, 5.5, y);
            line(18.5, y, 21, y);
        }
        box(9, 11, 6, 5, 0.8);
        QPainterPath shackle(QPointF(10, 11));
        shackle.lineTo(10, 9.5);
        shackle.cubicTo(10, 7, 14, 7, 14, 9.5);
        shackle.lineTo(14, 11);
        p.drawPath(shackle);
        break;
    }
    case Glyph::Refresh:
        p.drawArc(QRectF(4, 4, 16, 16), 42 * 16, 286 * 16);
        poly({{18.5, 2.5}, {18.5, 7}, {14, 7}});
        break;
    case Glyph::Target:
        circle(12, 12, 7);
        dot(12, 12, 1.6);
        line(12, 3, 12, 7);
        line(12, 17, 12, 21);
        line(3, 12, 7, 12);
        line(17, 12, 21, 12);
        break;
    case Glyph::Star:
        poly({{12, 3}, {14.5, 8.7}, {20.8, 9.3}, {16.1, 13.6},
              {17.6, 20}, {12, 16.7}, {6.4, 20}, {7.9, 13.6},
              {3.2, 9.3}, {9.5, 8.7}}, true);
        break;
    case Glyph::Undo:
    case Glyph::Redo: {
        if (glyph == Glyph::Redo) {
            p.translate(24, 0);
            p.scale(-1, 1);
        }
        poly({{8.5, 5.5}, {3.5, 10.5}, {8.5, 15.5}});
        QPainterPath back(QPointF(4, 10.5));
        back.lineTo(14, 10.5);
        back.cubicTo(21, 10.5, 21, 19, 14, 19);
        p.drawPath(back);
        break;
    }
    case Glyph::Cube:
        poly({{12, 3.5}, {20, 8}, {20, 16.5}, {12, 21}, {4, 16.5}, {4, 8}}, true);
        poly({{4, 8}, {12, 12.5}, {20, 8}});
        line(12, 12.5, 12, 21);
        break;
    case Glyph::Simulation:
        poly({{3.5, 19}, {11.5, 14}, {20.5, 19}});
        line(11.5, 14, 11.5, 4);
        line(17, 11.5, 17, 14.5);
        dot(17, 7.5, 2.4);
        break;
    case Glyph::PercentPlus:
        circle(7, 7, 2.2);
        circle(13, 16.5, 2.2);
        line(4.5, 19, 14.5, 5);
        line(15.5, 8.5, 21, 8.5);
        line(18.3, 5.7, 18.3, 11.3);
        break;
    case Glyph::Plus:
    case Glyph::Minus:
        line(5.5, 12, 18.5, 12);
        if (glyph == Glyph::Plus) line(12, 5.5, 12, 18.5);
        break;
    case Glyph::Assign:
        line(5.5, 9.5, 18.5, 9.5);
        line(5.5, 14.5, 18.5, 14.5);
        break;
    case Glyph::Interpolate:
        line(5, 17, 19, 7);
        dot(5, 17, 2.1);
        dot(12, 12, 2.1);
        dot(19, 7, 2.1);
        break;
    case Glyph::More:
        dot(5.5, 12, 1.5);
        dot(12, 12, 1.5);
        dot(18.5, 12, 1.5);
        break;
    case Glyph::Send:
        poly({{3.5, 10}, {20.5, 3.5}, {14, 20.5}, {10, 14}}, true);
        line(10, 14, 20.5, 3.5);
        break;
    case Glyph::Shield: {
        QPainterPath shield(QPointF(12, 3.5));
        shield.cubicTo(9.5, 5.2, 7, 6, 4.5, 6.4);
        shield.lineTo(4.5, 11.5);
        shield.cubicTo(4.5, 16, 7.5, 19, 12, 21);
        shield.cubicTo(16.5, 19, 19.5, 16, 19.5, 11.5);
        shield.lineTo(19.5, 6.4);
        shield.cubicTo(17, 6, 14.5, 5.2, 12, 3.5);
        p.drawPath(shield);
        check();
        break;
    }
    case Glyph::Lock: {
        box(5, 10.5, 14, 10, 2);
        QPainterPath shackle(QPointF(8, 10.5));
        shackle.lineTo(8, 7);
        shackle.cubicTo(8, 2.7, 16, 2.7, 16, 7);
        shackle.lineTo(16, 10.5);
        p.drawPath(shackle);
        line(12, 14, 12, 17);
        break;
    }
    case Glyph::Key:
        circle(8, 11.5, 4.2);
        line(12.2, 11.5, 21, 11.5);
        line(18, 11.5, 18, 15);
        line(21, 11.5, 21, 14);
        break;
    case Glyph::Warning:
        poly({{12, 3.5}, {21, 20}, {3, 20}}, true);
        line(12, 9, 12, 13.5);
        dot(12, 16.8, 0.9);
        break;
    case Glyph::Check:
        poly({{5, 12}, {9.5, 16.5}, {19, 7}});
        break;
    case Glyph::Stop:
        box(6, 6, 12, 12, 2);
        break;
    case Glyph::Eye: {
        QPainterPath eye(QPointF(3, 12));
        eye.cubicTo(8, 4.5, 16, 4.5, 21, 12);
        eye.cubicTo(16, 19.5, 8, 19.5, 3, 12);
        p.drawPath(eye);
        circle(12, 12, 2.6);
        break;
    }
    case Glyph::Link:
        p.drawArc(QRectF(3.5, 8, 11, 8), 60 * 16, 240 * 16);
        p.drawArc(QRectF(9.5, 8, 11, 8), -120 * 16, 240 * 16);
        line(8, 12, 16, 12);
        break;
    case Glyph::Filter:
        poly({{3.5, 5}, {20.5, 5}, {14, 12.5}, {14, 18.5},
              {10, 20}, {10, 12.5}}, true);
        break;
    case Glyph::Undock:
        poly({{12, 5}, {4.5, 5}, {4.5, 19.5}, {19, 19.5}, {19, 12}});
        poly({{14, 4.5}, {19.5, 4.5}, {19.5, 10}});
        line(19.5, 4.5, 10.5, 13.5);
        break;
    case Glyph::Minimize:
        box(4.5, 5, 15, 14);
        line(8.5, 15.5, 15.5, 15.5);
        break;
    case Glyph::Pin:
        poly({{14, 3.5}, {20, 9.5}, {17, 11}, {15.7, 16}, {13.8, 17.5},
              {6.5, 10.2}, {8, 8.3}, {13, 7}}, true);
        line(10.1, 13.9, 4, 20);
        break;
    case Glyph::Tool:
        poly({{19.6, 4.6}, {14.4, 4.4}, {11.4, 7.6}, {12.1, 11.3}, {4.7, 18.5},
              {7.5, 21}, {14.6, 13.8}, {18.2, 14}, {21, 11}, {20.8, 6.7},
              {17.1, 10.3}, {14.6, 7.8}}, true);
        break;
    case Glyph::Engine:
        poly({{4, 9}, {7, 9}, {9, 6.5}, {15.5, 6.5}, {17.5, 9}, {21, 9}, {21, 16},
              {18.5, 16}, {17, 19}, {8, 19}, {6, 16}, {4, 16}}, true);
        line(11, 4, 14, 4);
        line(12.5, 4, 12.5, 6.5);
        line(2.5, 10, 2.5, 15);
        break;
    case Glyph::Gauge:
        p.drawArc(QRectF(3.5, 4, 17, 17), -30 * 16, 240 * 16);
        line(12, 6, 12, 8);
        line(5.7, 12.5, 7.6, 12.5);
        line(16.5, 8.7, 12, 14);
        dot(12, 14, 1.2);
        break;
    case Glyph::Flash:
        poly({{13.5, 3}, {5.5, 13}, {11, 13}, {10.5, 21},
              {18.5, 10}, {13, 10}}, true);
        break;
    case Glyph::Wind: {
        QPainterPath wind(QPointF(3.5, 8));
        wind.lineTo(13, 8);
        wind.cubicTo(17, 8, 17, 3.5, 13.5, 3.5);
        wind.moveTo(3.5, 12);
        wind.lineTo(18, 12);
        wind.cubicTo(21.5, 12, 21.5, 7.5, 18.3, 7.5);
        wind.moveTo(3.5, 16);
        wind.lineTo(12, 16);
        wind.cubicTo(15.7, 16, 15.7, 20.5, 12, 20.5);
        p.drawPath(wind);
        break;
    }
    case Glyph::Droplet: {
        QPainterPath drop(QPointF(12, 3.5));
        drop.cubicTo(10.5, 6, 6.5, 10, 6.5, 14);
        drop.cubicTo(6.5, 21.5, 17.5, 21.5, 17.5, 14);
        drop.cubicTo(17.5, 10, 13.5, 6, 12, 3.5);
        p.drawPath(drop);
        break;
    }
    case Glyph::Code:
        poly({{8.5, 7}, {3.5, 12}, {8.5, 17}});
        poly({{15.5, 7}, {20.5, 12}, {15.5, 17}});
        line(13.5, 5, 10.5, 19);
        break;
    case Glyph::Trash:
        line(4.5, 7, 19.5, 7);
        poly({{9, 7}, {9, 4}, {15, 4}, {15, 7}});
        poly({{6.5, 7}, {7.5, 20}, {16.5, 20}, {17.5, 7}});
        line(10, 10.5, 10.5, 16.5);
        line(14, 10.5, 13.5, 16.5);
        break;
    case Glyph::User: {
        circle(12, 7.5, 3.4);
        QPainterPath shoulders(QPointF(4.5, 20));
        shoulders.cubicTo(4.5, 12, 19.5, 12, 19.5, 20);
        p.drawPath(shoulders);
        break;
    }
    case Glyph::Car:
        poly({{4, 17.5}, {4, 11.5}, {7, 6}, {17, 6}, {20, 11.5}, {20, 17.5}}, true);
        line(4, 12, 20, 12);
        line(6.5, 17.5, 6.5, 20);
        line(17.5, 17.5, 17.5, 20);
        dot(7.5, 14.7, 1);
        dot(16.5, 14.7, 1);
        break;
    case Glyph::List:
        for (int y : {6, 12, 18}) {
            dot(4.5, y, 0.9);
            line(8, y, 20, y);
        }
        break;
    case Glyph::Count:
        break;
    }
    p.restore();
}

namespace {

QIcon rasterIcon(Glyph glyph, const QColor &ink, int logicalSize, const QColor &checkedInk = {})
{
    QIcon result;
    if (logicalSize <= 0 || glyph == Glyph::Count)
        return result;

    const auto rasterize = [glyph, logicalSize](const QColor &tint, int scale, bool disabled) {
        const QString key = QStringLiteral("rx14-icon/%1/%2/%3/%4/%5")
            .arg(int(glyph)).arg(tint.rgba()).arg(logicalSize).arg(scale).arg(disabled);
        QPixmap raster;
        if (!QPixmapCache::find(key, &raster)) {
            raster = QPixmap(logicalSize * scale, logicalSize * scale);
            raster.setDevicePixelRatio(scale);
            raster.fill(Qt::transparent);
            QPainter painter(&raster);
            if (disabled)
                painter.setOpacity(0.5);
            paintIcon(painter, QRectF(0, 0, logicalSize, logicalSize), glyph, tint);
            painter.end();
            QPixmapCache::insert(key, raster);
        }
        return raster;
    };

    for (int scale : {1, 2, 3}) {
        result.addPixmap(rasterize(ink, scale, false));
        const QPixmap disabled = rasterize(ink, scale, true);
        result.addPixmap(disabled, QIcon::Disabled);
        if (checkedInk.isValid()) {
            const QPixmap checked = rasterize(checkedInk, scale, false);
            result.addPixmap(checked, QIcon::Normal, QIcon::On);
            result.addPixmap(checked, QIcon::Active, QIcon::On);
            result.addPixmap(disabled, QIcon::Disabled, QIcon::On);
        }
    }
    return result;
}

} // namespace

QIcon icon(Glyph glyph, int logicalSize)
{
    return icon(glyph, AppConfig::instance().colors.uiText, logicalSize);
}

QIcon icon(Glyph glyph, const QColor &ink, int logicalSize)
{
    return rasterIcon(glyph, ink, logicalSize);
}

QIcon toggleIcon(Glyph glyph, const QColor &checkedInk, int logicalSize)
{
    return rasterIcon(glyph, AppConfig::instance().colors.uiText, logicalSize, checkedInk);
}

} // namespace UI
