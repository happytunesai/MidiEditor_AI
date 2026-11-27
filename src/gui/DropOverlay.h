#ifndef DROPOVERLAY_H
#define DROPOVERLAY_H

/*
 * The drop target shown while a file is dragged over a drop area (the editor's
 * piano roll, the Transcribe tab): the area frosted behind a card with the
 * file's name and what a drop does - or, with a red frame, why it does not.
 *
 * The frosted background is one snapshot of the area, scaled down and up again:
 * no blur effect that renders the area on every frame. The overlay takes no
 * drops itself, so the drag goes on to its parent (the drop target).
 */

#include "Appearance.h"

#include <QFont>
#include <QImage>
#include <QPainter>
#include <QPainterPath>
#include <QPen>
#include <QPixmap>
#include <QWidget>

class DropOverlay : public QWidget {
public:
    explicit DropOverlay(QWidget *parent) : QWidget(parent) { hide(); }

    /** Shows the card over \a area (in the parent's coordinates). \a snapshot is
     *  the area as it looks without the overlay (empty: keep the last one). */
    void present(const QRect &area, const QPixmap &snapshot, const QString &title, const QString &detail,
                 bool ok) {
        _title = title;
        _detail = detail;
        _ok = ok;
        if (!snapshot.isNull()) _backdrop = frosted(snapshot);
        setGeometry(area);
        raise();
        show();
        update();
    }

    /** \a snapshot softened: small and back up, two cheap scalings. */
    static QPixmap frosted(const QPixmap &snapshot) {
        const QImage source = snapshot.toImage();
        if (source.isNull()) return QPixmap();
        const QSize tiny(qMax(1, source.width() / 14), qMax(1, source.height() / 14));
        const QSize back(qMax(1, source.width() / 3), qMax(1, source.height() / 3));
        return QPixmap::fromImage(source.scaled(tiny, Qt::IgnoreAspectRatio, Qt::SmoothTransformation)
                                      .scaled(back, Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
    }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        p.setRenderHint(QPainter::SmoothPixmapTransform);
        const bool dark = Appearance::shouldUseDarkMode();
        if (!_backdrop.isNull()) p.drawPixmap(rect(), _backdrop);
        p.fillRect(rect(), dark ? QColor(6, 10, 22, 150) : QColor(246, 248, 252, 160));

        const QColor accent = _ok ? Appearance::accentColor() : QColor(224, 82, 82);
        const qreal w = qMin<qreal>(width() - 48, 520);
        const qreal h = qMin<qreal>(height() - 48, 240);
        const QRectF card((width() - w) / 2.0, (height() - h) / 2.0, w, h);
        p.setPen(Qt::NoPen);
        p.setBrush(dark ? QColor(16, 23, 44, 225) : QColor(255, 255, 255, 230));
        p.drawRoundedRect(card, 18, 18);
        QPen dash(accent, 2.5, Qt::CustomDashLine);
        dash.setDashPattern({5.0, 3.5});
        p.setPen(dash);
        p.setBrush(Qt::NoBrush);
        p.drawRoundedRect(card.adjusted(10, 10, -10, -10), 12, 12);

        // an arrow into a tray (a cross into it when the drop does nothing)
        const QPointF c(card.center().x(), card.top() + 64);
        p.setPen(QPen(accent, 3.2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        if (_ok) {
            p.drawLine(QPointF(c.x(), c.y() - 26), QPointF(c.x(), c.y() + 6));
            p.drawLine(QPointF(c.x() - 11, c.y() - 5), QPointF(c.x(), c.y() + 6));
            p.drawLine(QPointF(c.x() + 11, c.y() - 5), QPointF(c.x(), c.y() + 6));
        } else {
            p.drawLine(QPointF(c.x() - 11, c.y() - 19), QPointF(c.x() + 11, c.y() + 3));
            p.drawLine(QPointF(c.x() + 11, c.y() - 19), QPointF(c.x() - 11, c.y() + 3));
        }
        QPainterPath tray;
        tray.moveTo(c.x() - 24, c.y() + 2);
        tray.lineTo(c.x() - 24, c.y() + 16);
        tray.lineTo(c.x() + 24, c.y() + 16);
        tray.lineTo(c.x() + 24, c.y() + 2);
        p.drawPath(tray);

        QFont titleFont = font();
        titleFont.setPointSizeF(titleFont.pointSizeF() * 1.45);
        titleFont.setBold(true);
        p.setFont(titleFont);
        p.setPen(dark ? QColor(236, 240, 250) : QColor(24, 30, 44));
        const QRectF titleRect(card.left() + 24, card.top() + 98, card.width() - 48, 34);
        p.drawText(titleRect, Qt::AlignCenter, _title);

        p.setFont(font());
        p.setPen(dark ? QColor(176, 188, 210) : QColor(80, 90, 110));
        const QRectF detailRect(card.left() + 28, titleRect.bottom() + 6, card.width() - 56,
                                card.bottom() - titleRect.bottom() - 24);
        p.drawText(detailRect, Qt::AlignHCenter | Qt::AlignTop | Qt::TextWordWrap, _detail);
    }

private:
    QPixmap _backdrop;
    QString _title;
    QString _detail;
    bool _ok = true;
};

#endif // DROPOVERLAY_H
