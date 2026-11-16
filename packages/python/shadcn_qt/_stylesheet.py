"""Pure-Python QSS renderer for the classic new-york + Zinc profile."""

from __future__ import annotations

from typing import Mapping, Tuple


def _rgb(value: str) -> Tuple[int, int, int]:
    raw = value.strip().lstrip("#")
    if len(raw) == 3:
        raw = "".join(character * 2 for character in raw)
    if len(raw) != 6:
        raise ValueError(value)
    return tuple(int(raw[index : index + 2], 16) for index in (0, 2, 4))  # type: ignore[return-value]


def _mix(foreground: str, background: str, opacity: float) -> str:
    try:
        fg = _rgb(foreground)
        bg = _rgb(background)
    except (TypeError, ValueError):
        return foreground
    channels = (
        round(fg[index] * opacity + bg[index] * (1.0 - opacity))
        for index in range(3)
    )
    return "#" + "".join(f"{channel:02x}" for channel in channels)


def _rgba(value: str, alpha: int) -> str:
    try:
        red, green, blue = _rgb(value)
    except (TypeError, ValueError):
        return value
    return f"rgba({red}, {green}, {blue}, {max(0, min(255, alpha))})"


def render_stylesheet(
    colors: Mapping[str, str],
    radius: Mapping[str, str],
    font: Mapping[str, str],
    *,
    designer_preview: bool = False,
) -> str:
    """Render the Qt approximation of shadcn/ui's classic new-york style."""

    c = colors
    r_sm = radius.get("sm", "4px")
    r_md = radius.get("md", "6px")
    r_lg = radius.get("lg", "8px")
    r_xl = radius.get("xl", "12px")
    sans = font.get("sansFamily", "sans-serif")
    font_rule = (
        "" if sans in {"sans-serif", "system-ui"} else f"  font-family: {sans};\n"
    )
    root_selector = "QWidget[shadcn_qt_component]" if designer_preview else "QWidget"
    window_rules = (
        ""
        if designer_preview
        else f"""QMainWindow, QDialog {{
  background-color: {c["background"]}; color: {c["foreground"]};
}}"""
    )
    menu_selector = (
        'QMenu[shadcn_qt_component], QListView[shadcn_qt_component]'
        if designer_preview
        else "QMenu, QListView"
    )
    tabs_tab_bar = 'QTabWidget[shadcn_qt_component="tabs"] QTabBar'
    tab_pane_widget = 'QTabWidget[shadcn_qt_component="tab-pane"]'
    tab_pane_stack = (
        f"{tab_pane_widget} "
        "QStackedWidget#qt_tabwidget_stackedwidget"
    )
    tab_pane_pages = f"{tab_pane_stack} > QWidget"
    tab_pane_bars = [f"{tab_pane_widget} QTabBar"]
    if not designer_preview:
        tab_pane_bars.append(
            'QTabBar[shadcn_qt_component="tab-pane-bar"]'
        )

    def tab_pane_selectors(suffix: str = "") -> str:
        return ",\n".join(f"{selector}{suffix}" for selector in tab_pane_bars)

    tab_pane_bar = tab_pane_selectors()
    tab_pane_tab = tab_pane_selectors("::tab")
    tab_pane_tab_first = tab_pane_selectors("::tab:first")
    tab_pane_tab_selected = tab_pane_selectors("::tab:selected")
    tab_pane_tab_hover = tab_pane_selectors("::tab:hover:!selected")
    tab_pane_tab_disabled = tab_pane_selectors("::tab:disabled")
    tab_pane_close_button = tab_pane_selectors("::close-button")
    tab_pane_close_hover = tab_pane_selectors("::close-button:hover")
    tab_pane_scroller = tab_pane_selectors("::scroller")

    primary_hover = _mix(c["primary"], c["background"], 0.90)
    primary_pressed = _mix(c["primary"], c["background"], 0.82)
    destructive_hover = _mix(c["destructive"], c["background"], 0.90)
    destructive_pressed = _mix(c["destructive"], c["background"], 0.82)
    secondary_hover = _mix(c["secondary"], c["background"], 0.80)
    accent_soft = _mix(c["accent"], c["background"], 0.72)
    muted_soft = _mix(c["muted"], c["background"], 0.50)
    disabled_foreground = _rgba(c["mutedForeground"], 128)
    overlay = "rgba(0, 0, 0, 204)"

    return f"""/* shadcn-qt profile: classic new-york + Zinc */
{root_selector} {{
  color: {c["foreground"]};
  background-color: transparent;
  font-size: 14px;
{font_rule}}}
{window_rules}
QWidget:disabled {{ color: {disabled_foreground}; }}

QToolTip {{
  background: {c["primary"]}; color: {c["primaryForeground"]};
  border: none; border-radius: {r_md}; padding: 6px 12px; font-size: 12px;
}}

/* Surfaces */
QFrame[shadcn_qt_component="card"] {{
  background: {c["card"]}; color: {c["cardForeground"]};
  border: 1px solid {c["border"]}; border-radius: {r_xl};
}}
QFrame[shadcn_qt_component="card"][elevated="true"] {{ border-color: {c["input"]}; }}
QFrame[shadcn_qt_component="alert"] {{
  background: {c["background"]}; color: {c["foreground"]};
  border: 1px solid {c["border"]}; border-radius: {r_lg};
}}
QFrame[shadcn_qt_component="alert"][variant="destructive"] {{
  color: {c["destructive"]}; border-color: {_rgba(c["destructive"], 128)};
}}

/* Text input family: h-9, rounded-md, px-3, shadow-sm, ring-1 */
QLineEdit[shadcn_qt_component="input"],
QPlainTextEdit[shadcn_qt_component="textarea"],
QTextEdit[shadcn_qt_component="text-edit"],
QKeySequenceEdit[shadcn_qt_component="key-sequence-edit"] {{
  background: {c["background"]}; color: {c["foreground"]};
  border: 1px solid {c["input"]}; border-radius: {r_md};
  padding: 6px 12px; selection-background-color: {c["primary"]};
  selection-color: {c["primaryForeground"]}; font-size: 14px;
}}
QLineEdit[shadcn_qt_component="input"] {{ min-height: 22px; }}
QPlainTextEdit[shadcn_qt_component="textarea"] {{ min-height: 44px; }}
QLineEdit[shadcn_qt_component="input"]:focus,
QPlainTextEdit[shadcn_qt_component="textarea"]:focus,
QTextEdit[shadcn_qt_component="text-edit"]:focus,
QKeySequenceEdit[shadcn_qt_component="key-sequence-edit"]:focus {{
  border: 1px solid {c["ring"]};
}}
QLineEdit[invalid="true"], QPlainTextEdit[invalid="true"],
QTextEdit[invalid="true"], QKeySequenceEdit[invalid="true"],
QAbstractSpinBox[invalid="true"] {{ border: 1px solid {c["destructive"]}; }}
QLineEdit[shadcn_qt_component="input"]:disabled,
QPlainTextEdit[shadcn_qt_component="textarea"]:disabled,
QTextEdit[shadcn_qt_component="text-edit"]:disabled,
QKeySequenceEdit[shadcn_qt_component="key-sequence-edit"]:disabled {{
  background: {muted_soft}; color: {disabled_foreground};
}}

/* Button: new-york uses 36/32/40px controls and compact type. */
QPushButton[shadcn_qt_component="button"] {{
  min-height: 20px; padding: 7px 16px; border-radius: {r_md};
  border: 1px solid transparent; font-size: 14px; font-weight: 500;
}}
QPushButton[shadcn_qt_component="button"][variant="default"] {{
  background: {c["primary"]}; color: {c["primaryForeground"]};
  border-color: {c["primary"]};
}}
QPushButton[shadcn_qt_component="button"][variant="default"]:hover {{
  background: {primary_hover}; border-color: {primary_hover};
}}
QPushButton[shadcn_qt_component="button"][variant="default"]:pressed {{
  background: {primary_pressed}; border-color: {primary_pressed};
}}
QPushButton[shadcn_qt_component="button"][variant="destructive"] {{
  background: {c["destructive"]}; color: {c["destructiveForeground"]};
  border-color: {c["destructive"]};
}}
QPushButton[shadcn_qt_component="button"][variant="destructive"]:hover {{
  background: {destructive_hover}; border-color: {destructive_hover};
}}
QPushButton[shadcn_qt_component="button"][variant="destructive"]:pressed {{
  background: {destructive_pressed}; border-color: {destructive_pressed};
}}
QPushButton[shadcn_qt_component="button"][variant="secondary"] {{
  background: {c["secondary"]}; color: {c["secondaryForeground"]};
}}
QPushButton[shadcn_qt_component="button"][variant="secondary"]:hover {{ background: {secondary_hover}; }}
QPushButton[shadcn_qt_component="button"][variant="outline"] {{
  background: {c["background"]}; color: {c["foreground"]}; border-color: {c["input"]};
}}
QPushButton[shadcn_qt_component="button"][variant="outline"]:hover {{
  background: {c["accent"]}; color: {c["accentForeground"]};
}}
QPushButton[shadcn_qt_component="button"][variant="ghost"] {{
  background: transparent; color: {c["foreground"]};
}}
QPushButton[shadcn_qt_component="button"][variant="ghost"]:hover {{
  background: {c["accent"]}; color: {c["accentForeground"]};
}}
QPushButton[shadcn_qt_component="button"][variant="link"] {{
  background: transparent; color: {c["primary"]}; border: none;
  text-decoration: none; padding-left: 0; padding-right: 0;
}}
QPushButton[shadcn_qt_component="button"][variant="link"]:hover {{ text-decoration: underline; }}
QPushButton[shadcn_qt_component="button"]:focus {{ border: 1px solid {c["ring"]}; }}
QPushButton[shadcn_qt_component="button"]:disabled {{
  background: {muted_soft}; color: {disabled_foreground}; border-color: transparent;
}}
QPushButton[shadcn_qt_component="button"][variant="outline"]:disabled {{ border-color: {c["border"]}; }}
QPushButton[shadcn_qt_component="button"][variant="ghost"]:disabled,
QPushButton[shadcn_qt_component="button"][variant="link"]:disabled {{ background: transparent; }}
QPushButton[shadcn_qt_component="button"][shadcnSize="sm"] {{
  min-height: 20px; padding: 5px 12px; font-size: 12px;
}}
QPushButton[shadcn_qt_component="button"][shadcnSize="lg"] {{ padding: 9px 32px; }}
QPushButton[shadcn_qt_component="button"][shadcnSize="icon"] {{ padding: 0; min-width: 34px; }}
QPushButton[shadcn_qt_component="button"][dialogRole="close"] {{
  color: {_rgba(c["foreground"], 178)}; font-size: 18px; padding: 0;
}}

QToolButton[shadcn_qt_component="tool-button"] {{
  background: transparent; color: {c["foreground"]}; border: 1px solid transparent;
  border-radius: {r_md}; padding: 6px; min-width: 20px; min-height: 20px;
}}
QToolButton[shadcn_qt_component="tool-button"]:hover {{ background: {c["accent"]}; color: {c["accentForeground"]}; }}
QToolButton[shadcn_qt_component="tool-button"]:pressed,
QToolButton[shadcn_qt_component="tool-button"]:checked {{ background: {c["accent"]}; }}
QToolButton[shadcn_qt_component="tool-button"][variant="outline"] {{ border-color: {c["input"]}; }}

/* Labels and typography */
QLabel[shadcn_qt_component="label"] {{ background: transparent; font-size: 14px; font-weight: 500; }}
QLabel[shadcn_qt_component="label"][variant="muted"] {{ color: {c["mutedForeground"]}; font-weight: 400; }}
QLabel[shadcn_qt_component="label"][variant="lead"] {{ color: {c["mutedForeground"]}; font-size: 20px; }}
QLabel[shadcn_qt_component="label"][variant="large"] {{ font-size: 18px; font-weight: 600; }}
QLabel[shadcn_qt_component="label"][variant="small"] {{ font-size: 14px; font-weight: 500; }}
QLabel[shadcn_qt_component="label"][variant="destructive"] {{ color: {c["destructive"]}; }}
QLabel[shadcn_qt_component="typography"] {{ background: transparent; font-size: 16px; }}
QLabel[shadcn_qt_component="typography"][level="h1"] {{ font-size: 36px; font-weight: 800; }}
QLabel[shadcn_qt_component="typography"][level="h2"] {{ font-size: 30px; font-weight: 600; border-bottom: 1px solid {c["border"]}; }}
QLabel[shadcn_qt_component="typography"][level="h3"] {{ font-size: 24px; font-weight: 600; }}
QLabel[shadcn_qt_component="typography"][level="h4"] {{ font-size: 20px; font-weight: 600; }}
QLabel[shadcn_qt_component="typography"][level="lead"] {{ font-size: 20px; color: {c["mutedForeground"]}; }}
QLabel[shadcn_qt_component="typography"][level="large"] {{ font-size: 18px; font-weight: 600; }}
QLabel[shadcn_qt_component="typography"][level="small"] {{ font-size: 14px; font-weight: 500; }}
QLabel[shadcn_qt_component="typography"][level="muted"] {{ font-size: 14px; color: {c["mutedForeground"]}; }}
QLabel[shadcn_qt_component="typography"][level="blockquote"] {{ border-left: 2px solid {c["border"]}; padding-left: 16px; }}
QLabel[shadcn_qt_component="typography"][level="code"] {{ background: {c["muted"]}; border-radius: {r_sm}; padding: 3px 5px; font-weight: 600; }}

QLabel[shadcn_qt_component="badge"] {{
  border-radius: {r_md}; padding: 2px 10px; font-size: 12px; font-weight: 600;
  border: 1px solid transparent;
}}
QLabel[shadcn_qt_component="badge"][variant="default"] {{ background: {c["primary"]}; color: {c["primaryForeground"]}; }}
QLabel[shadcn_qt_component="badge"][variant="secondary"] {{ background: {c["secondary"]}; color: {c["secondaryForeground"]}; }}
QLabel[shadcn_qt_component="badge"][variant="outline"] {{ background: transparent; color: {c["foreground"]}; border-color: {c["border"]}; }}
QLabel[shadcn_qt_component="badge"][variant="destructive"] {{ background: {c["destructive"]}; color: {c["destructiveForeground"]}; }}

/* Selection controls. Core widgets custom-paint their exact glyphs. */
QCheckBox[shadcn_qt_component="checkbox"],
QRadioButton[shadcn_qt_component="radio"],
QCheckBox[shadcn_qt_component="switch"] {{ background: transparent; spacing: 8px; }}
QCheckBox[shadcn_qt_component="checkbox"]::indicator,
QRadioButton[shadcn_qt_component="radio"]::indicator {{
  width: 15px; height: 15px; border: 1px solid {c["primary"]}; background: {c["background"]};
}}
QCheckBox[shadcn_qt_component="checkbox"]::indicator {{ border-radius: {r_sm}; }}
QRadioButton[shadcn_qt_component="radio"]::indicator {{ border-radius: 8px; }}
QCheckBox[shadcn_qt_component="checkbox"]::indicator:checked,
QRadioButton[shadcn_qt_component="radio"]::indicator:checked {{ background: {c["primary"]}; }}

/* Select and spin controls */
QComboBox[shadcn_qt_component="select"],
QComboBox[shadcn_qt_component="combobox"],
QComboBox[shadcn_qt_component="native-select"],
QDateTimeEdit[shadcn_qt_component="date-picker"],
QAbstractSpinBox[shadcn_qt_component="spin-box"] {{
  background: {c["background"]}; color: {c["foreground"]}; border: 1px solid {c["input"]};
  border-radius: {r_md}; min-height: 22px;
  selection-background-color: {c["primary"]}; selection-color: {c["primaryForeground"]};
}}
/* Qt already removes each complex control's button subcontrol from its edit
   field. Keep only the visual gap here instead of reserving that width twice. */
QComboBox[shadcn_qt_component="select"],
QComboBox[shadcn_qt_component="combobox"],
QComboBox[shadcn_qt_component="native-select"],
QDateTimeEdit[shadcn_qt_component="date-picker"] {{ padding: 6px 2px 6px 12px; }}
QAbstractSpinBox[shadcn_qt_component="spin-box"] {{ padding: 6px 4px 6px 12px; }}
QComboBox[shadcn_qt_component]:focus,
QDateTimeEdit[shadcn_qt_component="date-picker"]:focus,
QAbstractSpinBox[shadcn_qt_component="spin-box"]:focus {{ border-color: {c["ring"]}; }}
QComboBox[shadcn_qt_component]::drop-down {{
  subcontrol-origin: border; subcontrol-position: top right; width: 28px;
  margin: 2px; border: none; border-radius: {r_sm}; background: transparent;
}}
QComboBox[shadcn_qt_component]::drop-down:hover,
QComboBox[shadcn_qt_component]::drop-down:on {{ background: {c["accent"]}; }}
QComboBox[shadcn_qt_component]::down-arrow {{ image: none; width: 0; height: 0; }}
QDateTimeEdit[shadcn_qt_component="date-picker"]::drop-down {{
  subcontrol-origin: border; subcontrol-position: top right; width: 32px;
  border: none; background: transparent;
}}
QDateTimeEdit[shadcn_qt_component="date-picker"]::down-arrow {{ image: none; width: 0; height: 0; }}
QComboBox[shadcn_qt_component] QLineEdit {{ background: transparent; border: none; padding: 0; }}
QComboBox[shadcn_qt_component] QAbstractItemView {{
  background: transparent; color: {c["popoverForeground"]}; border: none;
  border-radius: 0; padding: 4px; outline: 0;
  selection-background-color: {c["accent"]}; selection-color: {c["accentForeground"]};
}}
QComboBox[shadcn_qt_component] QAbstractItemView::item {{
  min-height: 28px; padding: 2px 8px; border: none; border-radius: {r_sm};
}}
QComboBox[shadcn_qt_component] QAbstractItemView::item:selected {{
  background: {c["accent"]}; color: {c["accentForeground"]};
}}

QProgressBar[shadcn_qt_component="progress"] {{
  background: {_rgba(c["primary"], 51)}; border: none; border-radius: 4px; text-align: center;
}}
QProgressBar[shadcn_qt_component="progress"]::chunk {{ background: {c["primary"]}; border-radius: 4px; }}
QSlider[shadcn_qt_component="slider"]::groove:horizontal {{ height: 4px; background: {_rgba(c["primary"], 51)}; border-radius: 2px; }}
QSlider[shadcn_qt_component="slider"]::sub-page:horizontal {{ background: {c["primary"]}; border-radius: 2px; }}
QSlider[shadcn_qt_component="slider"]::handle:horizontal {{ width: 14px; margin: -6px 0; background: {c["background"]}; border: 2px solid {c["primary"]}; border-radius: 8px; }}
QSlider[shadcn_qt_component="slider"]::groove:vertical {{ width: 4px; background: {_rgba(c["primary"], 51)}; border-radius: 2px; }}
QSlider[shadcn_qt_component="slider"]::sub-page:vertical {{ background: {c["primary"]}; border-radius: 2px; }}
QSlider[shadcn_qt_component="slider"]::handle:vertical {{ height: 14px; margin: 0 -6px; background: {c["background"]}; border: 2px solid {c["primary"]}; border-radius: 8px; }}
QDial[shadcn_qt_component="dial"] {{ background: {c["secondary"]}; border: 1px solid {c["border"]}; border-radius: {r_lg}; }}

/* Tabs and disclosure */
QTabWidget[shadcn_qt_component="tabs"]::pane {{ border: none; top: 8px; }}
{tabs_tab_bar} {{ background: {c["muted"]}; border-radius: {r_lg}; }}
{tabs_tab_bar}::tab {{
  background: transparent; color: {c["mutedForeground"]}; border: none;
  border-radius: {r_md}; padding: 6px 12px; min-height: 20px; font-weight: 500;
}}
{tabs_tab_bar}::tab:selected {{ background: {c["background"]}; color: {c["foreground"]}; }}
{tabs_tab_bar}::tab:hover:!selected {{ background: {accent_soft}; color: {c["foreground"]}; }}
{tabs_tab_bar}::tab:focus {{ border: 1px solid {c["ring"]}; }}

/* Chrome-style document tabs: connected active surface, transparent strip. */
{tab_pane_widget} {{ background: transparent; border: none; }}
{tab_pane_widget}::pane {{
  background: {muted_soft}; border: 1px solid {c["border"]};
  border-top: 0; border-top-left-radius: 0; border-top-right-radius: 0;
  border-bottom-left-radius: {r_lg}; border-bottom-right-radius: {r_lg}; top: 0;
}}
{tab_pane_stack} {{ background: {muted_soft}; }}
{tab_pane_bar} {{
  background: transparent; border: none; padding: 3px;
}}
{tab_pane_tab} {{
  background: transparent; color: {c["mutedForeground"]};
  border: 1px solid transparent; border-right-color: {c["border"]};
  border-radius: {r_lg}; margin: 1px; padding: 6px 8px;
  min-width: 52px; min-height: 22px; font-weight: 500;
}}
{tab_pane_tab_first} {{ margin-left: 10px; }}
{tab_pane_tab_selected} {{
  background: {muted_soft}; color: {c["foreground"]};
  border-color: {c["input"]}; border-bottom-color: {muted_soft};
  margin-bottom: -1px;
}}
{tab_pane_tab_hover} {{
  background: {c["accent"]}; color: {c["accentForeground"]};
  border-color: {c["input"]}; border-bottom-color: {c["accent"]};
  margin-bottom: -1px;
}}
{tab_pane_tab_disabled} {{ color: {disabled_foreground}; }}
{tab_pane_close_button} {{
  subcontrol-position: right; width: 24px; height: 20px;
  margin-right: 0; border: none; border-radius: 9px;
  background: transparent;
}}
{tab_pane_close_hover} {{ background: {c["accent"]}; }}
{tab_pane_scroller} {{ width: 36px; }}

QFrame[shadcn_qt_component="accordion"] {{ background: transparent; border: none; }}
QFrame[shadcn_qt_component="collapsible"] {{ background: transparent; border: none; border-bottom: 1px solid {c["border"]}; border-radius: 0; }}
QFrame[shadcn_qt_component="collapsible"] QPushButton {{ text-align: left; padding-right: 32px; }}
QFrame[shadcn_qt_component="separator"] {{ background: {c["border"]}; border: none; }}
QSplitter[shadcn_qt_component="resizable"]::handle {{ background: {c["border"]}; width: 1px; height: 1px; }}
QAbstractScrollArea[shadcn_qt_component="scroll-area"] {{ background: transparent; border: none; border-radius: {r_md}; }}

QScrollBar:vertical {{ background: transparent; width: 10px; margin: 0; border: none; }}
QScrollBar:horizontal {{ background: transparent; height: 10px; margin: 0; border: none; }}
QScrollBar::handle {{ background: {c["border"]}; border-radius: 5px; min-width: 24px; min-height: 24px; margin: 2px; }}
QScrollBar::handle:hover {{ background: {c["mutedForeground"]}; }}
QScrollBar::add-line, QScrollBar::sub-line {{ width: 0; height: 0; border: none; }}
QScrollBar::add-page, QScrollBar::sub-page {{ background: transparent; }}

/* Forms and grouped controls */
QGroupBox[shadcn_qt_component="radio-group"] {{ background: transparent; border: none; margin: 0; padding: 0; }}
QFrame[shadcn_qt_component="field"] {{ background: transparent; border: none; }}
QFrame[shadcn_qt_component="field"][invalid="true"] {{ color: {c["destructive"]}; }}
QFrame[shadcn_qt_component="input-group"] {{
  background: {c["background"]}; border: 1px solid {c["input"]}; border-radius: {r_md};
}}
QFrame[shadcn_qt_component="input-group"][focused="true"] {{ border-color: {c["ring"]}; }}
QFrame[shadcn_qt_component="input-group"] QLineEdit,
QFrame[shadcn_qt_component="input-group"] QLineEdit:focus {{
  border: none; border-radius: 0; background: transparent; padding: 0; min-height: 0;
}}
QFrame[shadcn_qt_component="input-otp"] QLineEdit {{
  border-radius: 0; border-left: none; padding: 0;
  min-height: 34px; max-height: 34px;
}}
QFrame[shadcn_qt_component="input-otp"] QLineEdit[otpPosition="first"] {{ border-left: 1px solid {c["input"]}; border-top-left-radius: {r_md}; border-bottom-left-radius: {r_md}; }}
QFrame[shadcn_qt_component="input-otp"] QLineEdit[otpPosition="last"] {{ border-top-right-radius: {r_md}; border-bottom-right-radius: {r_md}; }}
QFrame[shadcn_qt_component="input-otp"] QLineEdit[otpPosition="only"] {{ border-left: 1px solid {c["input"]}; border-radius: {r_md}; }}
QFrame[shadcn_qt_component="input-otp"] QLineEdit:focus {{ border: 1px solid {c["ring"]}; }}

QToolButton[shadcn_qt_component="toggle"] {{
  background: transparent; color: {c["foreground"]}; border: 1px solid transparent;
  border-radius: {r_md}; padding: 7px 8px; min-width: 20px; font-size: 14px; font-weight: 500;
}}
QToolButton[shadcn_qt_component="toggle"]:hover {{ background: {c["muted"]}; color: {c["mutedForeground"]}; }}
QToolButton[shadcn_qt_component="toggle"][variant="outline"] {{ background: {c["background"]}; border-color: {c["input"]}; }}
QToolButton[shadcn_qt_component="toggle"][variant="outline"]:hover {{ background: {c["accent"]}; color: {c["accentForeground"]}; }}
QToolButton[shadcn_qt_component="toggle"]:checked {{ background: {c["accent"]}; color: {c["accentForeground"]}; }}
QToolButton[shadcn_qt_component="toggle"]:focus {{ border-color: {c["ring"]}; }}
QToolButton[shadcn_qt_component="toggle"][shadcnSize="sm"] {{ padding: 5px 6px; min-width: 30px; font-size: 12px; }}
QToolButton[shadcn_qt_component="toggle"][shadcnSize="lg"] {{ padding: 9px 10px; min-width: 38px; }}
QFrame[shadcn_qt_component="button-group"], QFrame[shadcn_qt_component="toggle-group"] {{ background: transparent; border: none; }}
QFrame[shadcn_qt_component="button-group"] QPushButton[groupPosition="first"],
QFrame[shadcn_qt_component="toggle-group"] QToolButton[groupPosition="first"] {{ border-top-right-radius: 0; border-bottom-right-radius: 0; }}
QFrame[shadcn_qt_component="button-group"] QPushButton[groupPosition="middle"],
QFrame[shadcn_qt_component="toggle-group"] QToolButton[groupPosition="middle"] {{ border-radius: 0; border-left: none; }}
QFrame[shadcn_qt_component="button-group"] QPushButton[groupPosition="last"],
QFrame[shadcn_qt_component="toggle-group"] QToolButton[groupPosition="last"] {{ border-top-left-radius: 0; border-bottom-left-radius: 0; border-left: none; }}

/* Data and content */
QLabel[shadcn_qt_component="avatar"] {{ background: transparent; border: none; font-weight: 600; }}
QFrame[shadcn_qt_component="skeleton"] {{ background: {_rgba(c["primary"], 26)}; border: none; border-radius: {r_md}; }}
QProgressBar[shadcn_qt_component="spinner"] {{ background: transparent; border: none; }}
QLabel[shadcn_qt_component="kbd"] {{ background: {c["muted"]}; color: {c["mutedForeground"]}; border: none; border-radius: {r_sm}; padding: 2px 4px; min-height: 16px; font-size: 12px; font-weight: 500; }}
QFrame[shadcn_qt_component="empty"] {{ background: transparent; border: 1px dashed {c["border"]}; border-radius: {r_lg}; }}
QFrame[shadcn_qt_component="item"] {{ background: transparent; border: 1px solid transparent; border-radius: {r_md}; }}
QFrame[shadcn_qt_component="item"]:hover {{ background: {accent_soft}; }}
QFrame[shadcn_qt_component="item"] QWidget#shadcnQtItemContent,
QFrame[shadcn_qt_component="item"] QWidget#shadcnQtItemAction,
QFrame[shadcn_qt_component="item"] QLabel {{ background: transparent; }}
QFrame[shadcn_qt_component="attachment"] {{ background: {muted_soft}; border: 1px solid {c["border"]}; border-radius: {r_md}; }}
QFrame[shadcn_qt_component="chart"] {{ background: {c["card"]}; border: 1px solid {c["border"]}; border-radius: {r_xl}; }}

QTableView[shadcn_qt_component="data-table"], QTableWidget[shadcn_qt_component="table"],
QCalendarWidget[shadcn_qt_component="calendar"] {{
  background: {c["background"]}; color: {c["foreground"]}; border: none;
  border-radius: {r_md}; selection-background-color: {c["primary"]}; selection-color: {c["primaryForeground"]};
  gridline-color: {c["border"]}; outline: 0;
}}
QTableView::item, QTableWidget::item {{ padding: 8px; border-bottom: 1px solid {c["border"]}; }}
QTableView::item:hover:!selected,
QTableWidget::item:hover:!selected {{ background: {muted_soft}; }}
QHeaderView::section {{ background: transparent; color: {c["mutedForeground"]}; border: none; border-bottom: 1px solid {c["border"]}; padding: 10px 8px; font-weight: 500; }}
QListView[shadcn_qt_component], QTreeView[shadcn_qt_component], QColumnView[shadcn_qt_component] {{
  background: {c["background"]}; alternate-background-color: {c["muted"]}; color: {c["foreground"]};
  border: 1px solid {c["border"]}; border-radius: {r_md}; outline: 0;
  selection-background-color: {c["accent"]}; selection-color: {c["accentForeground"]};
}}
QListView[shadcn_qt_component]::item, QTreeView[shadcn_qt_component]::item,
QColumnView[shadcn_qt_component]::item {{ padding: 6px 8px; border: none; border-radius: {r_sm}; }}
QListView[shadcn_qt_component]::item:hover:!selected,
QTreeView[shadcn_qt_component]::item:hover:!selected,
QColumnView[shadcn_qt_component]::item:hover:!selected {{ background: {c["accent"]}; color: {c["accentForeground"]}; }}

/* Keyboard focus. The selection controls and the slider paint their own ring
   in widgets/controls.py; these rules cover the item views, so a keyboard user
   can always see where the focus went. */
QTableView[shadcn_qt_component="data-table"]:focus,
QTableWidget[shadcn_qt_component="table"]:focus,
QListView[shadcn_qt_component]:focus,
QTreeView[shadcn_qt_component]:focus,
QColumnView[shadcn_qt_component]:focus {{ border: 1px solid {c["ring"]}; }}
QCalendarWidget[shadcn_qt_component="calendar"] QToolButton {{ background: transparent; border: none; border-radius: {r_md}; padding: 6px; }}
QCalendarWidget[shadcn_qt_component="calendar"] QToolButton:hover {{ background: {c["accent"]}; }}
QCalendarWidget[shadcn_qt_component="calendar"] QToolButton#qt_calendar_monthbutton {{ padding: 6px 22px 6px 8px; }}
QCalendarWidget[shadcn_qt_component="calendar"] QToolButton#qt_calendar_monthbutton::menu-indicator {{ image: none; width: 0; height: 0; }}
QCalendarWidget[shadcn_qt_component="calendar"] QWidget#qt_calendar_navigationbar {{ background: {c["background"]}; }}
QCalendarWidget[shadcn_qt_component="calendar"] QTableView {{
  background: {c["background"]}; color: {c["foreground"]}; border: none; outline: 0;
  selection-background-color: transparent; selection-color: {c["primaryForeground"]};
}}
QCalendarWidget[shadcn_qt_component="calendar"] QTableView::item {{
  background: transparent; color: {c["foreground"]}; border: none; padding: 4px;
}}
QCalendarWidget[shadcn_qt_component="calendar"] QTableView::item:selected {{
  background: transparent; color: {c["primaryForeground"]};
}}
QCalendarWidget[shadcn_qt_component="calendar"] QSpinBox {{
  background: {c["background"]}; color: {c["foreground"]}; border: 1px solid {c["input"]}; border-radius: {r_md};
}}

/* Conversation */
QFrame[shadcn_qt_component="bubble"] {{ background: {c["secondary"]}; color: {c["secondaryForeground"]}; border: none; border-radius: {r_lg}; }}
QFrame[shadcn_qt_component="bubble"][variant="outline"] {{ background: transparent; border: 1px solid {c["border"]}; }}
QFrame[shadcn_qt_component="bubble"][alignment="end"] {{ background: {c["primary"]}; color: {c["primaryForeground"]}; }}
QFrame[shadcn_qt_component="bubble"][alignment="end"] QLabel {{ color: {c["primaryForeground"]}; }}
QLabel[shadcn_qt_component="marker"] {{ color: {c["mutedForeground"]}; padding: 4px 8px; font-size: 12px; }}
QLabel[shadcn_qt_component="marker"][variant="separator"] {{ border-bottom: 1px solid {c["border"]}; }}
QScrollArea[shadcn_qt_component="message-scroller"] {{ background: transparent; border: 1px solid {c["border"]}; border-radius: {r_md}; }}

/* Overlays and menus */
QWidget[shadcn_qt_component="dialog-overlay"] {{ background: {overlay}; }}
QDialog[shadcn_qt_component="dialog"], QDialog[shadcn_qt_component="alert-dialog"] {{
  background: {c["background"]}; color: {c["foreground"]}; border: 1px solid {c["border"]}; border-radius: {r_lg};
}}
QDialog[shadcn_qt_component="sheet"], QDialog[shadcn_qt_component="drawer"] {{
  background: {c["background"]}; color: {c["foreground"]}; border: 1px solid {c["border"]}; border-radius: 0;
}}
QFrame[shadcn_qt_component="popover"], QFrame[shadcn_qt_component="hover-card"] {{
  background: {c["popover"]}; color: {c["popoverForeground"]}; border: 1px solid {c["border"]}; border-radius: {r_md};
}}
QFrame[shadcn_qt_component="toast"] {{ background: {c["background"]}; color: {c["foreground"]}; border: 1px solid {c["border"]}; border-radius: {r_md}; min-width: 320px; }}
QFrame[shadcn_qt_component="toast"][variant="destructive"] {{ border-color: {_rgba(c["destructive"], 128)}; color: {c["destructive"]}; }}
QFrame[shadcn_qt_component="toast"][variant="success"] {{ border-color: {c["primary"]}; }}
QLabel[shadcn_qt_component="tooltip"] {{ background: {c["primary"]}; color: {c["primaryForeground"]}; border: none; border-radius: {r_md}; padding: 6px 12px; font-size: 12px; }}

{menu_selector} {{
  background: {c["popover"]}; color: {c["popoverForeground"]}; border: 1px solid {c["border"]};
  border-radius: {r_md}; padding: 4px;
}}
QMenu::item {{ padding: 6px 24px 6px 8px; border-radius: {r_sm}; }}
QMenu::item:selected, QListView::item:selected {{ background: {c["accent"]}; color: {c["accentForeground"]}; }}
QMenu::item:disabled {{ color: {disabled_foreground}; }}
QMenu::separator {{ height: 1px; background: {c["border"]}; margin: 4px -4px; }}
QMenuBar[shadcn_qt_component="menubar"] {{ background: {c["background"]}; border: 1px solid {c["border"]}; border-radius: {r_md}; padding: 3px; }}
QMenuBar[shadcn_qt_component="menubar"]::item {{ padding: 5px 8px; border-radius: {r_sm}; }}
QMenuBar[shadcn_qt_component="menubar"]::item:selected {{ background: {c["accent"]}; }}

/* Navigation and remaining Qt-native mappings */
QFrame[shadcn_qt_component="sidebar"] {{ background: {c["card"]}; border: 1px solid {c["border"]}; border-radius: {r_md}; }}
QFrame[shadcn_qt_component="navigation-menu"], QFrame[shadcn_qt_component="breadcrumb"],
QFrame[shadcn_qt_component="pagination"], QFrame[shadcn_qt_component="direction"],
QFrame[shadcn_qt_component="message"], QFrame[shadcn_qt_component="sonner"] {{ background: transparent; border: none; }}
QFrame[shadcn_qt_component="command"] {{ background: {c["popover"]}; border: 1px solid {c["border"]}; border-radius: {r_md}; }}
QToolBar[shadcn_qt_component="toolbar"] {{ background: {c["background"]}; border: none; border-bottom: 1px solid {c["border"]}; spacing: 4px; padding: 4px; }}
QToolBar[shadcn_qt_component="toolbar"]::separator {{ background: {c["border"]}; width: 1px; height: 1px; margin: 4px; }}
QStatusBar[shadcn_qt_component="statusbar"] {{ background: {c["background"]}; color: {c["mutedForeground"]}; border-top: 1px solid {c["border"]}; }}
QStatusBar[shadcn_qt_component="statusbar"]::item {{ border: none; }}
QDockWidget[shadcn_qt_component="dock-widget"] {{ color: {c["foreground"]}; border: 1px solid {c["border"]}; }}
QDockWidget[shadcn_qt_component="dock-widget"]::title {{ background: {c["muted"]}; padding: 8px; border-bottom: 1px solid {c["border"]}; }}
QLCDNumber[shadcn_qt_component="lcd-number"] {{ background: {c["muted"]}; color: {c["primary"]}; border: 1px solid {c["border"]}; border-radius: {r_md}; }}
QFocusFrame[shadcn_qt_component="focus-frame"] {{ background: transparent; border: 1px solid {c["ring"]}; border-radius: {r_md}; }}
QMdiArea[shadcn_qt_component="mdi-area"] {{ background: {c["muted"]}; border: 1px solid {c["border"]}; }}
QMdiSubWindow[shadcn_qt_component="mdi-subwindow"] {{ background: {c["card"]}; border: 1px solid {c["border"]}; }}
QDialog[shadcn_qt_component="native-dialog"], QMainWindow[shadcn_qt_component="main-window"],
QWizardPage[shadcn_qt_component="wizard-page"], QWidget[shadcn_qt_component="widget"] {{ background: {c["background"]}; color: {c["foreground"]}; }}

/* Opt-in native QtWidgets compatibility layer. These selectors are more
   specific than the component defaults without changing custom subclasses. */
QWidget[shadcn_qt_native_adopted="true"] {{ color: {c["foreground"]}; }}
QWidget[shadcn_qt_native_adopted="true"]:disabled {{ color: {disabled_foreground}; }}
QLabel[shadcn_qt_native_adopted="true"] {{ background: transparent; font-weight: 400; }}

QPushButton[shadcn_qt_native_adopted="true"] {{ min-height: 20px; }}
QPushButton[shadcn_qt_native_adopted="true"][nativeKind="command-link"] {{
  background: {c["background"]}; color: {c["foreground"]}; border: 1px solid {c["border"]};
  border-radius: {r_lg}; padding: 12px 16px; text-align: left; min-height: 42px;
}}
QPushButton[shadcn_qt_native_adopted="true"][nativeKind="command-link"]:hover {{
  background: {c["accent"]}; border-color: {c["ring"]};
}}
QDialogButtonBox[shadcn_qt_component="dialog-button-box"] {{
  background: transparent; border: none; spacing: 8px;
}}

QCheckBox[shadcn_qt_native_adopted="true"],
QRadioButton[shadcn_qt_native_adopted="true"] {{
  background: transparent; spacing: 8px; min-height: 24px;
}}
QCheckBox[shadcn_qt_native_adopted="true"]::indicator,
QRadioButton[shadcn_qt_native_adopted="true"]::indicator {{ width: 16px; height: 16px; }}

QComboBox[shadcn_qt_native_adopted="true"]::drop-down,
QAbstractSpinBox[shadcn_qt_native_adopted="true"]::up-button,
QAbstractSpinBox[shadcn_qt_native_adopted="true"]::down-button {{
  subcontrol-origin: border; width: 28px; border: none; background: transparent;
}}
QComboBox[shadcn_qt_native_adopted="true"]::down-arrow,
QAbstractSpinBox[shadcn_qt_native_adopted="true"]::up-arrow,
QAbstractSpinBox[shadcn_qt_native_adopted="true"]::down-arrow {{ image: none; width: 0; height: 0; }}
QWidget[nativeGlyph="true"] {{ background: transparent; border: none; padding: 0; }}
QComboBox[shadcn_qt_native_adopted="true"]::drop-down:hover,
QAbstractSpinBox[shadcn_qt_native_adopted="true"]::up-button:hover,
QAbstractSpinBox[shadcn_qt_native_adopted="true"]::down-button:hover {{ background: {c["accent"]}; }}
QComboBox[shadcn_qt_native_adopted="true"]::drop-down {{
  margin: 2px; border-radius: {r_sm};
}}
QAbstractSpinBox[shadcn_qt_native_adopted="true"]::up-button {{
  subcontrol-position: top right; margin: 2px 2px 0 0; border-radius: {r_sm};
}}
QAbstractSpinBox[shadcn_qt_native_adopted="true"]::down-button {{
  subcontrol-position: bottom right; margin: 0 2px 2px 0; border-radius: {r_sm};
}}

QProgressBar[shadcn_qt_native_adopted="true"] {{
  min-height: 8px; max-height: 18px; color: {c["primaryForeground"]}; font-size: 11px;
}}
QSlider[shadcn_qt_native_adopted="true"] {{ min-height: 20px; min-width: 20px; }}
QDial[shadcn_qt_native_adopted="true"] {{ min-width: 64px; min-height: 64px; }}

QToolBox[shadcn_qt_component="toolbox"] {{
  background: {c["background"]}; border: 1px solid {c["border"]}; border-radius: {r_lg};
}}
QToolBox[shadcn_qt_component="toolbox"]::tab {{
  background: transparent; color: {c["mutedForeground"]}; border: none;
  border-bottom: 1px solid {c["border"]}; padding: 8px 12px; font-weight: 500;
}}
QToolBox[shadcn_qt_component="toolbox"]::tab:hover {{ background: {c["accent"]}; color: {c["accentForeground"]}; }}
QToolBox[shadcn_qt_component="toolbox"]::tab:selected {{ color: {c["foreground"]}; }}
QStackedWidget[shadcn_qt_component="stacked-widget"] {{
  background: {c["card"]}; border: 1px solid {c["border"]}; border-radius: {r_lg};
}}

QFrame[shadcn_qt_component="frame"][nativeKind="plain"] {{ background: transparent; border: none; }}
QFrame[shadcn_qt_component="frame"][nativeKind="panel"] {{
  background: {c["card"]}; border: 1px solid {c["border"]}; border-radius: {r_lg};
}}
QFrame[shadcn_qt_component="native-separator"] {{ background: {c["border"]}; border: none; }}
QFrame[shadcn_qt_component="native-separator"][nativeKind="hline"] {{ min-height: 1px; max-height: 1px; }}
QFrame[shadcn_qt_component="native-separator"][nativeKind="vline"] {{ min-width: 1px; max-width: 1px; }}
QGroupBox[shadcn_qt_component="group-box"] {{
  background: {c["card"]}; color: {c["foreground"]}; border: 1px solid {c["border"]};
  border-radius: {r_lg}; margin-top: 10px; padding: 0; font-weight: 500;
}}
QGroupBox[shadcn_qt_component="group-box"]::title {{
  subcontrol-origin: margin; subcontrol-position: top left; left: 8px; padding: 0 4px;
  background: {c["card"]}; color: {c["foreground"]};
}}
QSplitter[shadcn_qt_native_adopted="true"]::handle:hover {{ background: {c["ring"]}; }}

QAbstractScrollArea[shadcn_qt_native_adopted="true"] {{
  background: {c["background"]}; color: {c["foreground"]}; border: 1px solid {c["border"]};
  border-radius: {r_md}; outline: 0;
}}
QAbstractScrollArea[shadcn_qt_native_adopted="true"] QWidget#qt_scrollarea_viewport {{ background: {c["background"]}; }}
QAbstractItemView[shadcn_qt_native_adopted="true"],
QAbstractItemView[shadcn_qt_component="item-view"] {{
  background: {c["background"]}; alternate-background-color: {c["muted"]};
  selection-background-color: {c["accent"]}; selection-color: {c["accentForeground"]};
}}
QAbstractItemView[shadcn_qt_native_adopted="true"]::item:selected,
QAbstractItemView[shadcn_qt_native_adopted="true"]::item:selected:hover {{
  background: {c["accent"]}; color: {c["accentForeground"]};
}}
QTableView[shadcn_qt_native_adopted="true"], QTableWidget[shadcn_qt_native_adopted="true"] {{
  border: 1px solid {c["border"]}; border-radius: {r_md};
}}
QTableCornerButton::section {{ background: {c["muted"]}; border: none; border-bottom: 1px solid {c["border"]}; }}
QHeaderView[shadcn_qt_component="header-view"] {{ background: {c["background"]}; border: none; }}
QHeaderView::section:hover {{ background: {c["accent"]}; color: {c["accentForeground"]}; }}
QGraphicsView[shadcn_qt_component="graphics-view"] {{
  background: {c["muted"]}; border: 1px solid {c["border"]}; border-radius: {r_md};
}}

QMenu[shadcn_qt_native_adopted="true"]::indicator {{ width: 14px; height: 14px; }}
QMenu[shadcn_qt_native_adopted="true"]::right-arrow {{ width: 8px; height: 8px; }}
QToolBar[shadcn_qt_component="toolbar"]::handle {{ background: {c["border"]}; width: 2px; margin: 5px; }}
QToolBar[shadcn_qt_component="toolbar"]::separator {{ background: {c["border"]}; width: 1px; height: 1px; margin: 6px; }}
QDockWidget[shadcn_qt_component="dock-widget"]::close-button,
QDockWidget[shadcn_qt_component="dock-widget"]::float-button {{
  background: transparent; border: none; border-radius: {r_sm}; padding: 2px;
}}
QDockWidget[shadcn_qt_component="dock-widget"]::close-button:hover,
QDockWidget[shadcn_qt_component="dock-widget"]::float-button:hover {{ background: {c["accent"]}; }}

QDialog[shadcn_qt_component="native-dialog"] {{
  background: {c["background"]}; color: {c["foreground"]};
}}
QDialog[shadcn_qt_component="native-dialog"] QLabel {{ background: transparent; }}
QDialog[shadcn_qt_component="native-dialog"] QFrame {{ border-color: {c["border"]}; }}
QDialog[shadcn_qt_component="native-dialog"][nativeKind="message-box"] QLabel#qt_msgbox_label {{
  font-size: 16px; font-weight: 600;
}}
QDialog[shadcn_qt_component="native-dialog"][nativeKind="message-box"] QLabel#qt_msgbox_informativelabel {{
  color: {c["mutedForeground"]}; font-size: 14px; font-weight: 400;
}}
QDialog[shadcn_qt_component="native-dialog"][nativeKind="progress-dialog"] QProgressBar {{ min-height: 8px; }}
QDialog[shadcn_qt_component="native-dialog"][nativeKind="file-dialog"] QTreeView,
QDialog[shadcn_qt_component="native-dialog"][nativeKind="file-dialog"] QListView {{
  background: {c["background"]}; border: 1px solid {c["border"]}; border-radius: {r_md};
}}
QWizard[shadcn_qt_component="native-dialog"] {{ background: {c["background"]}; }}
QWizardPage[shadcn_qt_component="wizard-page"] {{ background: {c["background"]}; color: {c["foreground"]}; }}
QMainWindow[shadcn_qt_component="main-window"] {{ background: {c["background"]}; color: {c["foreground"]}; }}
QMdiArea[shadcn_qt_component="mdi-area"] {{ background: {c["muted"]}; border: 1px solid {c["border"]}; border-radius: {r_md}; }}
QMdiSubWindow[shadcn_qt_component="mdi-subwindow"] {{ background: {c["card"]}; border: 1px solid {c["border"]}; border-radius: {r_md}; }}
QSizeGrip[shadcn_qt_component="size-grip"] {{ background: transparent; width: 14px; height: 14px; }}
QRubberBand[shadcn_qt_component="rubber-band"] {{ background: {_rgba(c["ring"], 40)}; border: 1px solid {c["ring"]}; }}

/* Keep the selected document page connected after native QWidget fallbacks. */
{tab_pane_pages} {{ background: {muted_soft}; }}
"""


__all__ = ["render_stylesheet"]
