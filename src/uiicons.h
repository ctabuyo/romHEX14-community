#pragma once

#include <QColor>
#include <QIcon>

class QPainter;
class QRectF;

namespace UI {

enum class Glyph {
    Home, NewFile, Folder, FolderOpen, Library, Save, SaveAs, Close,
    Import, Export, Snapshot, Tile, Cascade, Previous, Next, Sync,
    Assistant, Optimize, Ignore, Factor, ResetFactor, Heatmap, Search,
    Settings, Document, Info, Help, Book, Table, Curve, Value, Block,
    Chip, Clock, Target, Star, Undo, Redo, Original, Cube, PercentPlus,
    Plus, Minus, Assign, Interpolate, First, Last, ChevronLeft,
    ChevronRight, ChevronDown, ArrowLeft, ArrowRight,
    ArrowUp, ArrowDown, More, Send, Shield, Lock, Key, Warning,
    Check, Stop, Eye, History, Link, Filter, CheckCircle,
    AlertCircle, Undock, Minimize, Pin, Tool, Engine, Gauge, Flash,
    Wind, Code, Trash, Refresh, User, Car,
    List, ArrowUpDown, Circle, Edit, Droplet, Simulation,
    Count
};

QIcon icon(Glyph glyph, int logicalSize = 20);
QIcon icon(Glyph glyph, const QColor &ink, int logicalSize = 20);
QIcon toggleIcon(Glyph glyph, const QColor &checkedInk, int logicalSize = 20);
inline QIcon icon(Glyph glyph, Qt::GlobalColor ink, int logicalSize = 20)
{
    return icon(glyph, QColor(ink), logicalSize);
}
void paintIcon(QPainter &painter, const QRectF &bounds, Glyph glyph, const QColor &ink);

} // namespace UI
