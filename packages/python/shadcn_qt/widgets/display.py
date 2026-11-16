"""Data-display, feedback, and conversation components."""

from __future__ import annotations

from typing import Any, Iterable, Optional, Sequence, Union

from shadcn_qt import _qt
from shadcn_qt.widgets._helpers import initialize_component, refresh_style
from shadcn_qt.widgets._icons import _VectorIconButton, _VectorIconGlyph
from shadcn_qt.widgets._style import (
    enable_antialiasing,
    semantic_color,
    semantic_radius,
    with_alpha,
)
from shadcn_qt.widgets.button import Button
from shadcn_qt.widgets.controls import Label

QtCore, QtGui, QtWidgets = _qt.qt_modules()


def _align_center() -> Any:
    value = getattr(QtCore.Qt, "AlignCenter", None)
    return value if value is not None else QtCore.Qt.AlignmentFlag.AlignCenter


def _align_vcenter() -> Any:
    value = getattr(QtCore.Qt, "AlignVCenter", None)
    return value if value is not None else QtCore.Qt.AlignmentFlag.AlignVCenter


class Avatar(QtWidgets.QLabel):
    def __init__(
        self,
        fallback: Union[str, Any] = "?",
        parent: Optional[Any] = None,
        *,
        size: int = 40,
    ) -> None:
        if isinstance(fallback, QtWidgets.QWidget) and parent is None:
            parent, fallback = fallback, "?"
        super().__init__(str(fallback), parent)
        initialize_component(self, "avatar")
        self._fallback = str(fallback)
        self._avatar_size = 40
        self.setAlignment(_align_center())
        self.setScaledContents(False)
        self.set_avatar_size(size)

    def get_fallback(self) -> str:
        return self._fallback

    def set_fallback(self, fallback: str) -> None:
        self._fallback = fallback
        if self.pixmap() is None or self.pixmap().isNull():
            self.setText(fallback)

    def avatar_size(self) -> int:
        return self._avatar_size

    def set_avatar_size(self, size: int) -> None:
        self._avatar_size = max(16, int(size))
        self.setFixedSize(self._avatar_size, self._avatar_size)
        refresh_style(self)

    def setImage(self, source: Union[str, Any]) -> bool:
        pixmap = (
            source if isinstance(source, QtGui.QPixmap) else QtGui.QPixmap(str(source))
        )
        if pixmap.isNull():
            self.clear()
            self.setText(self._fallback)
            return False
        self.setPixmap(pixmap)
        self.update()
        return True

    def paintEvent(self, event: Any) -> None:
        del event
        painter = QtGui.QPainter(self)
        enable_antialiasing(painter)
        bounds = QtCore.QRectF(self.rect()).adjusted(0.5, 0.5, -0.5, -0.5)
        muted = semantic_color(self, "muted", fallback_role="Button")
        border = semantic_color(self, "border", fallback_role="Mid")
        painter.setPen(QtGui.QPen(border, 1))
        painter.setBrush(muted)
        painter.drawEllipse(bounds)
        pixmap = self.pixmap()
        if pixmap is not None and not pixmap.isNull():
            painter.save()
            path = QtGui.QPainterPath()
            path.addEllipse(bounds.adjusted(1, 1, -1, -1))
            painter.setClipPath(path)
            aspect = getattr(QtCore.Qt, "KeepAspectRatioByExpanding", None)
            smooth = getattr(QtCore.Qt, "SmoothTransformation", None)
            if aspect is None:
                aspect = QtCore.Qt.AspectRatioMode.KeepAspectRatioByExpanding
                smooth = QtCore.Qt.TransformationMode.SmoothTransformation
            scaled = pixmap.scaled(self.size(), aspect, smooth)
            x = (self.width() - scaled.width()) // 2
            y = (self.height() - scaled.height()) // 2
            painter.drawPixmap(x, y, scaled)
            painter.restore()
        else:
            painter.setPen(semantic_color(self, "mutedForeground"))
            painter.drawText(self.rect(), int(_align_center()), self._fallback)

    getFallback = get_fallback
    setFallback = set_fallback
    getAvatarSize = avatar_size
    setAvatarSize = set_avatar_size
    fallback = _qt.qt_property(str, fget=get_fallback, fset=set_fallback)
    avatarSize = _qt.qt_property(int, fget=avatar_size, fset=set_avatar_size)


class Skeleton(QtWidgets.QFrame):
    def __init__(self, parent: Optional[Any] = None) -> None:
        super().__init__(parent)
        initialize_component(self, "skeleton")
        self.setMinimumHeight(16)
        effect = QtWidgets.QGraphicsOpacityEffect(self)
        self.setGraphicsEffect(effect)
        self._pulse = QtCore.QVariantAnimation(self)
        self._pulse.setDuration(1400)
        self._pulse.setLoopCount(-1)
        self._pulse.setKeyValueAt(0.0, 0.55)
        self._pulse.setKeyValueAt(0.5, 1.0)
        self._pulse.setKeyValueAt(1.0, 0.55)
        self._pulse.valueChanged.connect(lambda value: effect.setOpacity(float(value)))
        self._pulse.start()


class Spinner(QtWidgets.QProgressBar):
    def __init__(self, parent: Optional[Any] = None) -> None:
        super().__init__(parent)
        initialize_component(self, "spinner")
        self.setRange(0, 0)
        self.setTextVisible(False)
        self.setFixedSize(16, 16)
        self._angle = 0
        self._timer = QtCore.QTimer(self)
        self._timer.setInterval(40)
        self._timer.timeout.connect(self._advance)
        self._timer.start()

    def _advance(self) -> None:
        self._angle = (self._angle - 18) % 360
        self.update()

    def paintEvent(self, event: Any) -> None:
        del event
        painter = QtGui.QPainter(self)
        enable_antialiasing(painter)
        color = semantic_color(self, "primary", fallback_role="Highlight")
        painter.setPen(QtGui.QPen(with_alpha(color, 56), 2))
        bounds = QtCore.QRectF(self.rect()).adjusted(2, 2, -2, -2)
        painter.drawEllipse(bounds)
        pen = QtGui.QPen(color, 2)
        cap = getattr(QtCore.Qt, "RoundCap", None)
        if cap is None:
            cap = QtCore.Qt.PenCapStyle.RoundCap
        pen.setCapStyle(cap)
        painter.setPen(pen)
        painter.drawArc(bounds, self._angle * 16, 100 * 16)


class Kbd(QtWidgets.QLabel):
    def __init__(
        self, text: Union[str, Any] = "⌘K", parent: Optional[Any] = None
    ) -> None:
        if isinstance(text, QtWidgets.QWidget) and parent is None:
            parent, text = text, "⌘K"
        super().__init__(str(text), parent)
        initialize_component(self, "kbd")
        self.setAlignment(_align_center())


class Empty(QtWidgets.QFrame):
    def __init__(
        self,
        parent: Optional[Any] = None,
        *,
        title: str = "No results",
        description: str = "There is nothing here yet.",
    ) -> None:
        super().__init__(parent)
        initialize_component(self, "empty")
        layout = QtWidgets.QVBoxLayout(self)
        layout.setContentsMargins(24, 24, 24, 24)
        layout.setSpacing(8)
        layout.setAlignment(_align_center())
        self.titleLabel = Label(title, self, variant="large")
        self.descriptionLabel = Label(description, self, variant="muted")
        self.actionContainer = QtWidgets.QWidget(self)
        self.actionLayout = QtWidgets.QHBoxLayout(self.actionContainer)
        self.actionLayout.setContentsMargins(0, 0, 0, 0)
        layout.addStretch(1)
        layout.addWidget(self.titleLabel, 0, _align_center())
        layout.addWidget(self.descriptionLabel, 0, _align_center())
        layout.addWidget(self.actionContainer, 0, _align_center())
        layout.addStretch(1)

    def setAction(self, widget: Any) -> None:
        self.actionLayout.addWidget(widget)

    def get_title(self) -> str:
        return self.titleLabel.text()

    def set_title(self, value: str) -> None:
        self.titleLabel.setText(value)

    def get_description(self) -> str:
        return self.descriptionLabel.text()

    def set_description(self, value: str) -> None:
        self.descriptionLabel.setText(value)

    getTitle = get_title
    setTitle = set_title
    getDescription = get_description
    setDescription = set_description
    title = _qt.qt_property(str, fget=get_title, fset=set_title)
    description = _qt.qt_property(str, fget=get_description, fset=set_description)


class _ItemActionButton(Button):
    def __init__(self, parent: Any) -> None:
        super().__init__("", parent, variant="ghost", size="icon")
        self.setAccessibleName("Open item")

    def sizeHint(self) -> Any:
        return QtCore.QSize(36, 36)

    def minimumSizeHint(self) -> Any:
        return QtCore.QSize(36, 36)

    def _icon_path(self) -> Any:
        center = QtCore.QRectF(self.rect()).center()
        path = QtGui.QPainterPath()
        path.moveTo(center.x() - 2.0, center.y() - 4.0)
        path.lineTo(center.x() + 2.0, center.y())
        path.lineTo(center.x() - 2.0, center.y() + 4.0)
        return path

    def paintEvent(self, event: Any) -> None:
        super().paintEvent(event)
        painter = QtGui.QPainter(self)
        enable_antialiasing(painter)
        color = semantic_color(self, "foreground")
        if not self.isEnabled():
            color = with_alpha(color, 128)
        pen = QtGui.QPen(color, 1.5)
        cap = getattr(QtCore.Qt, "RoundCap", None)
        join = getattr(QtCore.Qt, "RoundJoin", None)
        if cap is None:
            cap = QtCore.Qt.PenCapStyle.RoundCap
            join = QtCore.Qt.PenJoinStyle.RoundJoin
        pen.setCapStyle(cap)
        pen.setJoinStyle(join)
        painter.setPen(pen)
        painter.drawPath(self._icon_path())


class Item(QtWidgets.QFrame):
    triggered = _qt.qt_signal()

    def __init__(
        self,
        parent: Optional[Any] = None,
        *,
        title: str = "Item",
        description: str = "",
    ) -> None:
        super().__init__(parent)
        initialize_component(self, "item")
        layout = QtWidgets.QHBoxLayout(self)
        layout.setContentsMargins(12, 10, 12, 10)
        layout.setSpacing(12)
        self.media = Label("", self)
        self.content = QtWidgets.QWidget(self)
        self.content.setObjectName("shadcnQtItemContent")
        self.content.setAutoFillBackground(False)
        content_layout = QtWidgets.QVBoxLayout(self.content)
        content_layout.setContentsMargins(0, 0, 0, 0)
        content_layout.setSpacing(2)
        self.titleLabel = Label(title, self, variant="small")
        self.descriptionLabel = Label(description, self, variant="muted")
        content_layout.addWidget(self.titleLabel)
        content_layout.addWidget(self.descriptionLabel)
        self.actionContainer = QtWidgets.QWidget(self)
        self.actionContainer.setObjectName("shadcnQtItemAction")
        self.actionContainer.setFixedSize(36, 36)
        self.actionContainer.setAutoFillBackground(False)
        action_layout = QtWidgets.QHBoxLayout(self.actionContainer)
        action_layout.setContentsMargins(0, 0, 0, 0)
        self.action = _ItemActionButton(self.actionContainer)
        action_layout.addWidget(self.action)
        self.action.clicked.connect(self.triggered)
        layout.addWidget(self.media)
        layout.addWidget(self.content, 1)
        layout.addWidget(self.actionContainer, 0, _align_vcenter())

    def get_title(self) -> str:
        return self.titleLabel.text()

    def set_title(self, title: str) -> None:
        self.titleLabel.setText(title)

    def get_description(self) -> str:
        return self.descriptionLabel.text()

    def set_description(self, description: str) -> None:
        self.descriptionLabel.setText(description)
        self.descriptionLabel.setVisible(bool(description))

    getTitle = get_title
    setTitle = set_title
    getDescription = get_description
    setDescription = set_description
    title = _qt.qt_property(str, fget=get_title, fset=set_title)
    description = _qt.qt_property(str, fget=get_description, fset=set_description)


class Table(QtWidgets.QTableWidget):
    def __init__(self, parent: Optional[Any] = None) -> None:
        super().__init__(parent)
        initialize_component(self, "table")
        self.setAlternatingRowColors(False)
        self.setShowGrid(False)
        self.verticalHeader().setVisible(False)
        self.verticalHeader().setDefaultSectionSize(40)
        self.horizontalHeader().setFixedHeight(40)


class DataTable(QtWidgets.QTableView):
    rowActivated = _qt.qt_signal(int)
    cellEdited = _qt.qt_signal(int, int, str)

    def __init__(self, parent: Optional[Any] = None) -> None:
        super().__init__(parent)
        initialize_component(self, "data-table")
        self.setAccessibleName("Data table")
        self._source_model = QtGui.QStandardItemModel(self)
        self._proxy_model = QtCore.QSortFilterProxyModel(self)
        self._proxy_model.setSourceModel(self._source_model)
        self.setModel(self._proxy_model)
        self.setSortingEnabled(True)
        self.setShowGrid(False)
        self.verticalHeader().setVisible(False)
        self.verticalHeader().setDefaultSectionSize(40)
        self.horizontalHeader().setFixedHeight(40)
        self._editable = False
        self._suspend_edits = False
        self.doubleClicked.connect(self._on_double_clicked)
        self._source_model.itemChanged.connect(self._on_item_changed)

    def setRows(self, headers: Sequence[str], rows: Iterable[Sequence[Any]]) -> None:
        self._suspend_edits = True
        try:
            self._source_model.clear()
            header_labels = list(headers)
            self._source_model.setHorizontalHeaderLabels(header_labels)
            row_count = 0
            for row in rows:
                items = []
                for value in row:
                    item = QtGui.QStandardItem(str(value))
                    item.setEditable(self._editable)
                    items.append(item)
                self._source_model.appendRow(items)
                row_count += 1
            self.resizeColumnsToContents()
        finally:
            self._suspend_edits = False
        self.setAccessibleDescription(
            f"{row_count} rows, {len(header_labels)} columns"
        )
        self.viewport().update()

    def set_editable(self, editable: bool) -> None:
        """Allow in-place editing of every cell."""
        self._editable = bool(editable)
        editable_flag = _item_flag("ItemIsEditable")
        self._suspend_edits = True
        try:
            for row in range(self._source_model.rowCount()):
                for column in range(self._source_model.columnCount()):
                    item = self._source_model.item(row, column)
                    if item is None:
                        continue
                    item.setEditable(self._editable)
                    if not self._editable:
                        item.setFlags(item.flags() & ~editable_flag)
        finally:
            self._suspend_edits = False

    def is_editable(self) -> bool:
        return self._editable

    def columnWidths(self) -> dict[str, int]:
        """Return the current column widths keyed by header label."""
        return {
            label: self.columnWidth(column) for column, label in enumerate(self.headers())
        }

    def setColumnWidths(self, widths: Any) -> None:
        """Apply widths given as ``{header: px}`` or ``{column index: px}``."""
        for key, width in dict(widths).items():
            column = self._column_index(key)
            if column < 0:
                raise KeyError(f"unknown column {key!r}")
            self.setColumnWidth(column, int(width))

    def sort_by(self, key: Any, ascending: bool = True) -> None:
        """Sort by a header label or column index, ascending by default."""
        column = self._column_index(key)
        if column < 0:
            raise KeyError(f"unknown column {key!r}")
        order = _qt.qt_enum(
            QtCore.Qt, "AscendingOrder" if ascending else "DescendingOrder", "SortOrder"
        )
        self.sortByColumn(column, order)

    def _column_index(self, key: Any) -> int:
        if isinstance(key, int) and not isinstance(key, bool):
            return key if 0 <= key < self._source_model.columnCount() else -1
        labels = self.headers()
        try:
            return labels.index(str(key))
        except ValueError:
            return -1

    def _on_item_changed(self, item: Any) -> None:
        if self._suspend_edits:
            return
        self.cellEdited.emit(item.row(), item.column(), item.text())

    def setFilterText(self, text: str) -> None:
        self._proxy_model.setFilterFixedString(text)
        self.viewport().update()

    def headers(self) -> list[str]:
        return [
            self._source_model.headerData(column, _qt_orientation_horizontal(), 0)
            or ""
            for column in range(self._source_model.columnCount())
        ]

    def rowData(self, row: int) -> dict[str, Any]:
        """Return one source-model row as a header-keyed mapping."""
        if row < 0 or row >= self._source_model.rowCount():
            raise IndexError(f"row {row} is out of range")
        labels = self.headers()
        return {
            labels[column]: self._source_model.item(row, column).text()
            if self._source_model.item(row, column) is not None
            else ""
            for column in range(self._source_model.columnCount())
        }

    def activateRow(self, row: int) -> None:
        """Select a source-model row and announce it through ``rowActivated``."""
        if row < 0 or row >= self._source_model.rowCount():
            raise IndexError(f"row {row} is out of range")
        proxy_index = self._proxy_model.mapFromSource(
            self._source_model.index(row, 0)
        )
        if proxy_index.isValid():
            self.selectRow(proxy_index.row())
        self.rowActivated.emit(row)

    def _on_double_clicked(self, index: Any) -> None:
        source = self._proxy_model.mapToSource(index)
        if not source.isValid():
            return
        item = self._source_model.item(source.row(), source.column())
        if item is not None and item.isEditable():
            return
        self.rowActivated.emit(source.row())

    def paintEvent(self, event: Any) -> None:
        super().paintEvent(event)
        if self._proxy_model.rowCount():
            return
        painter = QtGui.QPainter(self.viewport())
        painter.setPen(semantic_color(self, "mutedForeground"))
        message = "No matching rows" if self._source_model.rowCount() else "No rows"
        painter.drawText(self.viewport().rect(), int(_align_center()), message)


def _qt_orientation_horizontal() -> Any:
    value = getattr(QtCore.Qt, "Horizontal", None)
    return value if value is not None else QtCore.Qt.Orientation.Horizontal


def _item_flag(name: str) -> Any:
    value = getattr(QtCore.Qt, name, None)
    if value is not None:
        return value
    return getattr(QtCore.Qt.ItemFlag, name)


def _style_state(name: str) -> Any:
    value = getattr(QtWidgets.QStyle, name, None)
    if value is not None:
        return value
    return getattr(QtWidgets.QStyle.StateFlag, name)


class _CalendarDelegate(QtWidgets.QStyledItemDelegate):
    """Paint QCalendarWidget cells with new-york day-button geometry."""

    def paint(self, painter: Any, option: Any, index: Any) -> None:
        painter.save()
        enable_antialiasing(painter)
        view = self.parent()
        foreground = semantic_color(view, "foreground", fallback_role="WindowText")
        muted = semantic_color(view, "muted", fallback_role="AlternateBase")
        muted_foreground = semantic_color(view, "mutedForeground")
        primary = semantic_color(view, "primary", fallback_role="Highlight")
        primary_foreground = semantic_color(
            view, "primaryForeground", fallback_role="HighlightedText"
        )
        accent = semantic_color(view, "accent", fallback_role="AlternateBase")
        text = str(index.data() or "")
        rect = QtCore.QRectF(option.rect)
        if index.row() == 0:
            painter.setPen(_qt_pen_none())
            painter.setBrush(muted)
            painter.drawRect(rect)
            painter.setPen(muted_foreground)
            painter.drawText(rect, int(_align_center()), text)
            painter.restore()
            return

        side = min(32.0, rect.height() - 4.0)
        day_rect = QtCore.QRectF(
            rect.center().x() - side / 2,
            rect.center().y() - side / 2,
            side,
            side,
        )
        selected = bool(option.state & _style_state("State_Selected")) or (
            view.currentIndex() == index
        )
        hovered = bool(option.state & _style_state("State_MouseOver"))
        enabled = bool(option.state & _style_state("State_Enabled"))
        day_radius = min(
            semantic_radius(view, "md"),
            day_rect.height() / 2.0,
        )
        if selected:
            painter.setPen(_qt_pen_none())
            painter.setBrush(primary)
            painter.drawRoundedRect(day_rect, day_radius, day_radius)
            painter.setPen(primary_foreground)
        elif hovered:
            painter.setPen(_qt_pen_none())
            painter.setBrush(accent)
            painter.drawRoundedRect(day_rect, day_radius, day_radius)
            painter.setPen(foreground)
        else:
            painter.setPen(foreground if enabled else muted_foreground)
        painter.drawText(day_rect, int(_align_center()), text)
        painter.restore()


def _qt_pen_none() -> Any:
    value = getattr(QtCore.Qt, "NoPen", None)
    if value is not None:
        return value
    return QtCore.Qt.PenStyle.NoPen


class _CalendarMonthIndicator(_VectorIconGlyph):
    def __init__(self, parent: Any) -> None:
        super().__init__("chevron-down", parent)


class Calendar(QtWidgets.QCalendarWidget):
    def __init__(self, parent: Optional[Any] = None) -> None:
        super().__init__(parent)
        initialize_component(self, "calendar")
        self.setGridVisible(False)
        no_vertical_header = getattr(
            QtWidgets.QCalendarWidget, "NoVerticalHeader", None
        )
        if no_vertical_header is None:
            no_vertical_header = (
                QtWidgets.QCalendarWidget.VerticalHeaderFormat.NoVerticalHeader
            )
        self.setVerticalHeaderFormat(no_vertical_header)
        self._navigation_indicators = []
        for object_name, icon_name, accessible_name in (
            ("qt_calendar_prevmonth", "chevron-left", "Previous month"),
            ("qt_calendar_nextmonth", "chevron-right", "Next month"),
        ):
            button = self.findChild(QtWidgets.QToolButton, object_name)
            if button is not None:
                button.setIcon(QtGui.QIcon())
                button.setText("")
                button.setAccessibleName(accessible_name)
                button.setFixedSize(32, 32)
                indicator = _VectorIconGlyph(icon_name, button)
                indicator.setGeometry(button.rect())
                indicator.show()
                self._navigation_indicators.append(indicator)
        self._month_button = self.findChild(
            QtWidgets.QToolButton, "qt_calendar_monthbutton"
        )
        self._month_indicator = None
        if self._month_button is not None:
            self._month_button.setIcon(QtGui.QIcon())
            self._month_button.installEventFilter(self)
            self._month_indicator = _CalendarMonthIndicator(self._month_button)
            self._layout_month_indicator()
        self._sync_text_formats()
        self._install_delegate()
        self.currentPageChanged.connect(
            lambda *_: QtCore.QTimer.singleShot(0, self._install_delegate)
        )

    def _install_delegate(self) -> None:
        calendar_view = self.findChild(
            QtWidgets.QTableView, "qt_calendar_calendarview"
        )
        if calendar_view is not None:
            if getattr(self, "_calendar_view", None) is not calendar_view:
                calendar_view.installEventFilter(self)
                self._calendar_view = calendar_view
            calendar_view.setMouseTracking(True)
            calendar_view.verticalHeader().setMinimumSectionSize(36)
            calendar_view.verticalHeader().setDefaultSectionSize(36)
            calendar_view.setItemDelegate(_CalendarDelegate(calendar_view))

    def _layout_month_indicator(self) -> None:
        if self._month_button is None or self._month_indicator is None:
            return
        self._month_indicator.setGeometry(
            max(0, self._month_button.width() - 20),
            0,
            16,
            self._month_button.height(),
        )
        self._month_indicator.show()
        self._month_indicator.raise_()

    def eventFilter(self, watched: Any, event: Any) -> bool:
        if watched is getattr(self, "_month_button", None):
            resize = getattr(QtCore.QEvent, "Resize", None)
            show = getattr(QtCore.QEvent, "Show", None)
            if resize is None:
                resize = QtCore.QEvent.Type.Resize
                show = QtCore.QEvent.Type.Show
            if event.type() in (resize, show):
                self._layout_month_indicator()
        calendar_view = getattr(self, "_calendar_view", None)
        if watched is calendar_view:
            paint = getattr(QtCore.QEvent, "Paint", None)
            if paint is None:
                paint = QtCore.QEvent.Type.Paint
            if event.type() == paint and not isinstance(
                calendar_view.itemDelegate(), _CalendarDelegate
            ):
                calendar_view.setItemDelegate(_CalendarDelegate(calendar_view))
        return super().eventFilter(watched, event)

    def _sync_text_formats(self) -> None:
        foreground = semantic_color(self, "foreground", fallback_role="WindowText")
        text_format = QtGui.QTextCharFormat()
        text_format.setForeground(foreground)
        days = (
            "Monday",
            "Tuesday",
            "Wednesday",
            "Thursday",
            "Friday",
            "Saturday",
            "Sunday",
        )
        day_scope = getattr(QtCore.Qt, "DayOfWeek", None)
        for name in days:
            day = getattr(QtCore.Qt, name, None)
            if day is None:
                day = getattr(day_scope, name)
            self.setWeekdayTextFormat(day, text_format)
        self.setHeaderTextFormat(text_format)

    def changeEvent(self, event: Any) -> None:
        palette_change = getattr(QtCore.QEvent, "PaletteChange", None)
        if palette_change is None:
            palette_change = QtCore.QEvent.Type.PaletteChange
        if event.type() == palette_change:
            self._sync_text_formats()
            month_indicator = getattr(self, "_month_indicator", None)
            if month_indicator is not None:
                month_indicator.update()
            for indicator in getattr(self, "_navigation_indicators", ()):
                indicator.update()
            self._install_delegate()
        super().changeEvent(event)

    def showEvent(self, event: Any) -> None:
        super().showEvent(event)
        QtCore.QTimer.singleShot(0, self._install_delegate)


def _parse_chart_values(values: Union[str, Iterable[float]]) -> list[float]:
    if isinstance(values, str):
        parts = [part for part in values.split(",") if part.strip()]
    else:
        parts = list(values)
    return [float(value.strip() if isinstance(value, str) else value) for value in parts]


class Chart(QtWidgets.QFrame):
    """A lightweight, dependency-free line or bar chart."""

    TYPES = ("line", "bar")

    def __init__(
        self,
        parent: Optional[Any] = None,
        *,
        chart_type: str = "line",
        values: Union[str, Iterable[float]] = "12, 28, 18, 42, 34",
    ) -> None:
        super().__init__(parent)
        initialize_component(self, "chart")
        self.setAccessibleName("Chart")
        self._chart_type = "line"
        self._values = []
        self._series: list[dict[str, Any]] = []
        self._show_grid = True
        self._hover_index = -1
        self.setMouseTracking(True)
        self.setMinimumSize(160, 100)
        self.set_chart_type(chart_type)
        self.set_values(values)

    def get_chart_type(self) -> str:
        return self._chart_type

    def set_chart_type(self, chart_type: str) -> None:
        if chart_type not in self.TYPES:
            raise ValueError(f"chart_type must be one of {self.TYPES}")
        self._chart_type = chart_type
        self.update()
        refresh_style(self)
        self._sync_accessible_description()

    def get_values(self) -> str:
        return ", ".join(f"{value:g}" for value in self._values)

    def set_values(self, values: Union[str, Iterable[float]]) -> None:
        # Clearing the Designer property yields an empty string, which must mean
        # "no data" rather than a parse error.
        self._values = _parse_chart_values(values)
        self._hover_index = -1
        self.update()
        self._sync_accessible_description()

    def valuesList(self) -> list[float]:
        return list(self._values)

    def get_show_grid(self) -> bool:
        return self._show_grid

    def set_show_grid(self, show: bool) -> None:
        show = bool(show)
        if show == self._show_grid:
            return
        self._show_grid = show
        self.update()

    def add_series(
        self, name: str, values: Union[str, Iterable[float]], color: Any = None
    ) -> None:
        """Append an extra series; the primary one still comes from ``values``."""
        parsed = _parse_chart_values(values)
        self._series.append({"name": str(name), "values": parsed, "color": color})
        self._hover_index = -1
        self.update()
        self._sync_accessible_description()

    def clear_series(self) -> None:
        if not self._series:
            return
        self._series.clear()
        self._hover_index = -1
        self.update()
        self._sync_accessible_description()

    def series(self) -> list[tuple[str, list[float]]]:
        """Return every series as ``(name, values)``; the primary one is first."""
        return [(name, list(values)) for name, values, _ in self._series_entries()]

    def seriesCount(self) -> int:
        return len(self._series_entries())

    def _series_entries(self) -> list[tuple[str, list[float], Any]]:
        entries: list[tuple[str, list[float], Any]] = []
        if self._values:
            entries.append(("", list(self._values), self._series_color(0)))
        for position, item in enumerate(self._series):
            entries.append(
                (
                    item["name"],
                    list(item["values"]),
                    item["color"] or self._series_color(position + 1),
                )
            )
        return entries

    def _series_names(self, entries: list[tuple[str, list[float], Any]]) -> list[str]:
        return [name or f"Series {position + 1}" for position, (name, _, _) in enumerate(entries)]

    def _all_values(self) -> list[float]:
        values: list[float] = list(self._values)
        for item in self._series:
            values.extend(item["values"])
        return values

    def _value_count(self) -> int:
        return max((len(values) for _, values, _ in self._series_entries()), default=0)

    def _series_color(self, index: int) -> Any:
        base = semantic_color(self, "primary", fallback_role="Highlight")
        if index <= 0:
            return base
        hue, saturation, value, alpha = base.getHsv()
        if hue < 0:
            hue = 220
            saturation = max(saturation, 140)
        return QtGui.QColor.fromHsv(
            (hue + index * 57) % 360, max(140, saturation), max(150, value), alpha
        )

    def hovered_index(self) -> int:
        return self._hover_index

    def set_hovered_index(self, index: int) -> None:
        """Highlight one data point, or -1 to clear the highlight."""
        if not self._values or index < 0 or index >= len(self._values):
            index = -1
        if index == self._hover_index:
            return
        self._hover_index = index
        self.update()

    def index_at(self, x: float) -> int:
        """Map a horizontal widget coordinate onto a value index."""
        count = self._value_count()
        if not count:
            return -1
        bounds = self._plot_rect()
        if not bounds.width():
            return 0
        ratio = (x - bounds.left()) / float(bounds.width())
        ratio = min(1.0, max(0.0, ratio))
        last = count - 1
        if self._chart_type == "bar":
            return min(last, int(ratio * count))
        if last <= 0:
            return 0
        return int(round(ratio * last))

    def tooltipText(self, index: Optional[int] = None) -> str:
        """Return the hover readout for ``index``, or for the hovered point."""
        position = self._hover_index if index is None else index
        entries = self._series_entries()
        if position < 0 or position >= self._value_count():
            return ""
        if len(entries) > 1:
            names = self._series_names(entries)
            parts = [
                f"{name} {values[position]:g}"
                for name, values in zip(names, (values for _, values, _ in entries))
                if position < len(values)
            ]
            return " · ".join(parts)
        return f"Value {self._values[position]:g}"

    def _legend_entries(self) -> list[tuple[str, Any]]:
        entries = self._series_entries()
        if len(entries) < 2:
            return []
        return list(zip(self._series_names(entries), (color for _, _, color in entries)))

    def _legend_height(self) -> float:
        if not self._legend_entries():
            return 0.0
        return float(self.fontMetrics().height()) + 4.0

    def _plot_rect(self) -> Any:
        inset = 12
        gutter = 34 if self._show_grid else 0
        top = inset + (self._legend_height() + 4.0 if self._legend_entries() else 0.0)
        return self.rect().adjusted(inset + gutter, int(top), -inset, -inset)

    def _axis_ticks(self) -> list[tuple[float, str]]:
        values = self._all_values()
        if not values:
            return []
        low, high = min(values), max(values)
        middle = (low + high) / 2
        return [(high, f"{high:g}"), (middle, f"{middle:g}"), (low, f"{low:g}")]

    def mouseMoveEvent(self, event: Any) -> None:
        super().mouseMoveEvent(event)
        position = getattr(event, "position", None)
        if position is not None:
            x = position().x()
        else:  # Qt5 exposes the point through pos() only
            x = event.pos().x()
        self.set_hovered_index(self.index_at(x))

    def leaveEvent(self, event: Any) -> None:
        super().leaveEvent(event)
        self.set_hovered_index(-1)

    def _sync_accessible_description(self) -> None:
        values = self._all_values()
        if not values:
            self.setAccessibleDescription("Empty chart")
            return
        low, high = min(values), max(values)
        series = self.seriesCount()
        prefix = f"{series} series, " if series > 1 else ""
        self.setAccessibleDescription(
            f"{self._chart_type.title()} chart, {prefix}{len(values)} values "
            f"from {low:g} to {high:g}"
        )

    def paintEvent(self, event: Any) -> None:
        super().paintEvent(event)
        painter = QtGui.QPainter(self)
        antialias = getattr(QtGui.QPainter, "Antialiasing", None)
        if antialias is None:
            antialias = QtGui.QPainter.RenderHint.Antialiasing
        painter.setRenderHint(antialias, True)
        values = self._all_values()
        if not values:
            painter.setPen(semantic_color(self, "mutedForeground"))
            painter.drawText(self.rect(), int(_align_center()), "No data")
            return
        entries = self._series_entries()
        bounds = self._plot_rect()
        low, high = min(values), max(values)
        span = high - low or 1.0
        if self._show_grid:
            self._paint_grid(painter)
        count = self._value_count()
        if self._chart_type == "bar":
            no_pen = getattr(QtCore.Qt, "NoPen", None)
            if no_pen is None:
                no_pen = QtCore.Qt.PenStyle.NoPen
            painter.setPen(no_pen)
            cell_width = bounds.width() / max(1, count)
            slot = cell_width * 0.7 / max(1, len(entries))
            for position, (_, series_values, color) in enumerate(entries):
                painter.setBrush(color)
                for index, value in enumerate(series_values):
                    height = max(2.0, (value - low) / span * bounds.height())
                    painter.drawRect(
                        QtCore.QRectF(
                            bounds.left()
                            + index * cell_width
                            + cell_width * 0.15
                            + position * slot,
                            bounds.bottom() - height,
                            slot * 0.92,
                            height,
                        )
                    )
        else:
            step = bounds.width() / max(1, count - 1)
            for _, series_values, color in entries:
                painter.setPen(QtGui.QPen(color, 2))
                points = [
                    QtCore.QPointF(
                        bounds.left() + index * step,
                        bounds.bottom() - (value - low) / span * bounds.height(),
                    )
                    for index, value in enumerate(series_values)
                ]
                for start, end in zip(points, points[1:]):
                    painter.drawLine(start, end)
                if 0 <= self._hover_index < len(points):
                    painter.setBrush(color)
                    point = points[self._hover_index]
                    painter.drawEllipse(point, 3.0, 3.0)
        self._paint_legend(painter)
        self._paint_tooltip(painter)

    def _paint_legend(self, painter: Any) -> None:
        legend = self._legend_entries()
        if not legend:
            return
        metric = painter.fontMetrics()
        painter.setPen(semantic_color(self, "mutedForeground"))
        x = 12.0
        baseline = 12.0 + metric.ascent()
        for name, color in legend:
            painter.setPen(_qt_pen_none())
            painter.setBrush(color)
            painter.drawEllipse(
                QtCore.QPointF(x + 3.0, 12.0 + metric.height() / 2.0), 3.0, 3.0
            )
            painter.setPen(semantic_color(self, "mutedForeground"))
            painter.drawText(QtCore.QPointF(x + 10.0, baseline), name)
            x += 10.0 + metric.horizontalAdvance(name) + 16.0

    def _paint_grid(self, painter: Any) -> None:
        bounds = self._plot_rect()
        grid_color = with_alpha(semantic_color(self, "mutedForeground"), 64)
        painter.setPen(QtGui.QPen(grid_color, 1))
        metric = painter.fontMetrics()
        for step, (value, text) in enumerate(self._axis_ticks()):
            y = bounds.top() + bounds.height() * step / 2.0
            painter.drawLine(
                QtCore.QPointF(bounds.left(), y), QtCore.QPointF(bounds.right(), y)
            )
            painter.setPen(semantic_color(self, "mutedForeground"))
            painter.drawText(
                QtCore.QRectF(
                    0.0,
                    y - metric.height() / 2.0,
                    bounds.left() - 6.0,
                    float(metric.height()),
                ),
                int(_align_center()),
                text,
            )
            painter.setPen(QtGui.QPen(grid_color, 1))

    def _paint_tooltip(self, painter: Any) -> None:
        text = self.tooltipText()
        if not text:
            return
        bounds = self._plot_rect()
        metric = painter.fontMetrics()
        padding = 6.0
        width = float(metric.horizontalAdvance(text)) + padding * 2
        height = float(metric.height()) + padding
        count = max(1, self._value_count())
        if self._chart_type == "bar":
            cell = bounds.width() / count
            center_x = bounds.left() + cell * (self._hover_index + 0.5)
        else:
            step = bounds.width() / max(1, count - 1)
            center_x = bounds.left() + step * self._hover_index
        values = self._all_values()
        entries = self._series_entries()
        anchor = entries[0][1] if entries else []
        low, high = min(values), max(values)
        span = high - low or 1.0
        value = anchor[self._hover_index] if self._hover_index < len(anchor) else high
        center_y = bounds.bottom() - (value - low) / span * bounds.height()
        left = min(max(0.0, center_x - width / 2), float(self.width()) - width)
        top = center_y - height - 10.0
        if top < 0.0:
            top = min(float(self.height()) - height, center_y + 10.0)
        box = QtCore.QRectF(left, top, width, height)
        painter.setPen(_qt_pen_none())
        painter.setBrush(semantic_color(self, "primary", fallback_role="Highlight"))
        painter.drawRoundedRect(box, 4.0, 4.0)
        painter.setPen(
            semantic_color(self, "primaryForeground", fallback_role="HighlightedText")
        )
        painter.drawText(box, int(_align_center()), text)

    getChartType = get_chart_type
    setChartType = set_chart_type
    getValues = get_values
    setValues = set_values
    getShowGrid = get_show_grid
    setShowGrid = set_show_grid
    indexAt = index_at
    hoveredIndex = hovered_index
    setHoveredIndex = set_hovered_index
    plotRect = _plot_rect
    addSeries = add_series
    clearSeries = clear_series
    chartType = _qt.qt_property(str, fget=get_chart_type, fset=set_chart_type)
    values = _qt.qt_property(str, fget=get_values, fset=set_values)
    showGrid = _qt.qt_property(bool, fget=get_show_grid, fset=set_show_grid)


class Typography(QtWidgets.QLabel):
    """shadcn typography presets exposed as a Designer-editable Qt widget."""

    LEVELS = (
        "h1",
        "h2",
        "h3",
        "h4",
        "p",
        "blockquote",
        "code",
        "lead",
        "large",
        "small",
        "muted",
    )

    def __init__(
        self,
        text: Union[str, Any] = "Typography",
        parent: Optional[Any] = None,
        *,
        level: str = "p",
    ) -> None:
        if isinstance(text, QtWidgets.QWidget) and parent is None:
            parent, text = text, "Typography"
        super().__init__(str(text), parent)
        initialize_component(self, "typography")
        self._level = "p"
        self.setWordWrap(True)
        self.set_level(level)

    def get_level(self) -> str:
        return self._level

    def set_level(self, level: str) -> None:
        if level not in self.LEVELS:
            raise ValueError(f"level must be one of {self.LEVELS}")
        self._level = level
        refresh_style(self)

    getLevel = get_level
    setLevel = set_level
    level = _qt.qt_property(str, fget=get_level, fset=set_level)


class Attachment(QtWidgets.QFrame):
    removed = _qt.qt_signal()

    def __init__(
        self,
        parent: Optional[Any] = None,
        *,
        name: str = "attachment",
        detail: str = "",
    ) -> None:
        super().__init__(parent)
        initialize_component(self, "attachment")
        layout = QtWidgets.QHBoxLayout(self)
        layout.setContentsMargins(10, 8, 10, 8)
        self.nameLabel = Label(name, self, variant="small")
        self.detailLabel = Label(detail, self, variant="muted")
        self.removeButton = _VectorIconButton(
            "close", self, accessible_name="Remove attachment"
        )
        self.removeButton.clicked.connect(self.removed)
        layout.addWidget(self.nameLabel)
        layout.addWidget(self.detailLabel, 1)
        layout.addWidget(self.removeButton)


class Marker(QtWidgets.QLabel):
    VARIANTS = ("default", "status", "separator")

    def __init__(
        self,
        text: Union[str, Any] = "Status",
        parent: Optional[Any] = None,
        *,
        variant: str = "default",
    ) -> None:
        if isinstance(text, QtWidgets.QWidget) and parent is None:
            parent, text = text, "Status"
        super().__init__(str(text), parent)
        initialize_component(self, "marker")
        self._variant = "default"
        self.set_variant(variant)

    def get_variant(self) -> str:
        return self._variant

    def set_variant(self, variant: str) -> None:
        if variant not in self.VARIANTS:
            raise ValueError(f"variant must be one of {self.VARIANTS}")
        self._variant = variant
        refresh_style(self)

    getVariant = get_variant
    setVariant = set_variant
    variant = _qt.qt_property(str, fget=get_variant, fset=set_variant)


class Bubble(QtWidgets.QFrame):
    VARIANTS = ("default", "secondary", "outline")
    ALIGNMENTS = ("start", "end")

    def __init__(
        self,
        text: Union[str, Any] = "Message",
        parent: Optional[Any] = None,
        *,
        variant: str = "default",
        alignment: str = "start",
    ) -> None:
        if isinstance(text, QtWidgets.QWidget) and parent is None:
            parent, text = text, "Message"
        super().__init__(parent)
        initialize_component(self, "bubble")
        self._variant = "default"
        self._alignment = "start"
        layout = QtWidgets.QVBoxLayout(self)
        layout.setContentsMargins(12, 8, 12, 8)
        self.contentLabel = Label(str(text), self)
        self.contentLabel.setWordWrap(True)
        layout.addWidget(self.contentLabel)
        self.set_variant(variant)
        self.set_alignment(alignment)

    def text(self) -> str:
        return self.contentLabel.text()

    def setText(self, text: str) -> None:
        self.contentLabel.setText(text)

    def get_variant(self) -> str:
        return self._variant

    def set_variant(self, variant: str) -> None:
        if variant not in self.VARIANTS:
            raise ValueError(f"variant must be one of {self.VARIANTS}")
        self._variant = variant
        refresh_style(self)

    def get_alignment(self) -> str:
        return self._alignment

    def set_alignment(self, alignment: str) -> None:
        if alignment not in self.ALIGNMENTS:
            raise ValueError(f"alignment must be one of {self.ALIGNMENTS}")
        self._alignment = alignment
        refresh_style(self)

    getVariant = get_variant
    setVariant = set_variant
    getAlignment = get_alignment
    setAlignment = set_alignment
    getContent = text
    setContent = setText
    content = _qt.qt_property(str, fget=text, fset=setText)
    variant = _qt.qt_property(str, fget=get_variant, fset=set_variant)
    alignment = _qt.qt_property(str, fget=get_alignment, fset=set_alignment)


class Message(QtWidgets.QFrame):
    def __init__(
        self,
        parent: Optional[Any] = None,
        *,
        author: str = "",
        content: str = "",
    ) -> None:
        super().__init__(parent)
        initialize_component(self, "message")
        layout = QtWidgets.QVBoxLayout(self)
        layout.setContentsMargins(0, 4, 0, 4)
        layout.setSpacing(4)
        self.authorLabel = Label(author, self, variant="small")
        self.bubble = Bubble(content, self)
        layout.addWidget(self.authorLabel)
        layout.addWidget(self.bubble)

    def get_author(self) -> str:
        return self.authorLabel.text()

    def set_author(self, author: str) -> None:
        self.authorLabel.setText(author)

    def get_content(self) -> str:
        return self.bubble.text()

    def set_content(self, content: str) -> None:
        self.bubble.setText(content)

    getAuthor = get_author
    setAuthor = set_author
    getContent = get_content
    setContent = set_content
    author = _qt.qt_property(str, fget=get_author, fset=set_author)
    content = _qt.qt_property(str, fget=get_content, fset=set_content)


class MessageScroller(QtWidgets.QScrollArea):
    def __init__(self, parent: Optional[Any] = None) -> None:
        super().__init__(parent)
        initialize_component(self, "message-scroller")
        self.setWidgetResizable(True)
        self.viewportWidget = QtWidgets.QWidget(self)
        self.messageLayout = QtWidgets.QVBoxLayout(self.viewportWidget)
        self.messageLayout.setContentsMargins(8, 8, 8, 8)
        self.messageLayout.setSpacing(8)
        self.messageLayout.addStretch(1)
        self.setWidget(self.viewportWidget)

    def addMessage(self, message: Any) -> None:
        self.messageLayout.insertWidget(self.messageLayout.count() - 1, message)
        QtCore.QTimer.singleShot(0, self.scrollToBottom)

    def scrollToBottom(self) -> None:
        bar = self.verticalScrollBar()
        bar.setValue(bar.maximum())


__all__ = [
    "Attachment",
    "Avatar",
    "Bubble",
    "Calendar",
    "Chart",
    "DataTable",
    "Empty",
    "Item",
    "Kbd",
    "Marker",
    "Message",
    "MessageScroller",
    "Skeleton",
    "Spinner",
    "Table",
    "Typography",
]
