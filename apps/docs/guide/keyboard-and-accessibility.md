# Keyboard and accessibility

Composite widgets are built from focusable Qt children, so they inherit the
stock tab order and the standard activation keys. Where the browser component
defines a richer keyboard model, the widget implements it natively and exposes
the same state to assistive technology.

## Keyboard model

| Component | Keys | Behavior |
|---|---|---|
| `Accordion` | Down / Up / Home / End | Moves focus between section triggers without opening them |
| `Accordion` | Enter / Space | Toggles the focused section (native `QPushButton` activation) |
| `Carousel` | Left / Right / Home / End | Moves to the previous or next slide, or to the first/last slide |
| `InputOTP` | Left / Right / Home / End | Moves the caret between digit slots |
| `InputOTP` | Backspace (empty slot) | Clears the previous slot and moves focus into it |
| `InputOTP` | Ctrl+V / Cmd+V | Distributes the clipboard text across the remaining slots |
| `Command` | Down / Up | Moves from the search field into the result list |
| `Command` | Return / Enter | Activates the highlighted command |
| `Dialog`, `AlertDialog`, `Sheet`, `Drawer` | Escape | Closes the dialog |

`Carousel` accepts focus (`StrongFocus`) so its arrow keys are reachable; the
slide keys wrap according to the `wrap` property. `Command` keeps its result
list in the tab order as well, so both the keyboard model and plain Tab
traversal work.

Widgets that wrap Qt-native controls (`Select`, `Combobox`, `DatePicker`,
`Menu`, `DataTable`, `Calendar`, `Slider`) do not add their own key handling:
they keep the corresponding `QComboBox`, `QDateEdit`, `QMenu`, `QTableView`,
`QCalendarWidget`, and `QSlider` behavior, including arrow-key navigation and
menu mnemonics.

## Accessibility metadata

| Component | Accessible name | Accessible description |
|---|---|---|
| `Accordion` | `Accordion` | Number of sections |
| `Accordion` section trigger | `<title>: expanded` / `<title>: collapsed` | — |
| `Carousel` | `Carousel` | `Slide N of M` or `No slides` |
| `Carousel` buttons | `Previous slide` / `Next slide` | — |
| `InputOTP` | `One-time code` | — |
| `InputOTP` slot | `Digit N of M` | — |
| `Command` | `Command menu` | — |
| `Command` search / results | `Command search` / `Command results` | — |
| `Chart` | `Chart` | `<Line or Bar> chart, N values from low to high`, or `Empty chart` |
| `DataTable` | `Data table` | `N rows, M columns` |
| `Collapsible` trigger | `<title>: expanded` / `<title>: collapsed` | — |
| `Dialog` close button | `Close` | — |

Names are updated whenever the underlying state changes, so a screen reader
reads the current slide or row count rather than the value captured at
construction time. The metadata lives in the existing Qt accessibility
properties, so `QAccessible`, Qt Designer, and automation tools that read
`accessibleName`/`accessibleDescription` observe it without extra integration.

## Focus visibility

A keyboard model is only usable when the focus is visible, so every focusable
Core widget draws a ring while it holds focus:

| Control | Where the ring comes from |
|---|---|
| `Checkbox`, `RadioButton`, `Switch` | Painted around the indicator in `widgets/controls.py` |
| `Slider` | Painted around the groove in `widgets/controls.py` |
| `DataTable`, `Command` results, list/tree views | `:focus` border in the generated style sheet |
| `Button`, `Toggle`, inputs, `Select`, `Combobox`, `DatePicker`, `SpinBox` | `:focus` border in the generated style sheet |
| `Tabs`, `TabPane` | `::tab:focus` border in the generated style sheet |

The ring colour is the `ring` token, so it follows the theme like every other
surface. Two controls need custom painting: a Qt style sheet can style
subcontrols but cannot draw outside the widget, and the slider handle border is
the same colour as the ring in every bundled theme.

## Testing keyboard behavior

Keyboard and accessibility behavior is covered by
`packages/python/tests/test_keyboard_and_accessibility.py`. Tests post real key
events through the application event loop:

```python
from shadcn_qt import _qt

QtCore, QtGui, QtWidgets = _qt.qt_modules()


def press(widget, key_name):
    event = QtGui.QKeyEvent(
        _qt.qt_enum(QtCore.QEvent, "KeyPress", "Type"),
        _qt.qt_enum(QtCore.Qt, key_name, "Key"),
        _qt.qt_enum(QtCore.Qt, "NoModifier", "KeyboardModifier"),
    )
    QtWidgets.QApplication.sendEvent(widget, event)
    QtWidgets.QApplication.processEvents()


press(accordion.triggers()[0], "Key_Down")
assert accordion.triggers()[1].hasFocus()
```

`qt_enum` resolves both the Qt 5 flat spelling (`Qt.Key_Down`) and the Qt 6
scoped spelling (`Qt.Key.Key_Down`), which keeps the tests binding-neutral.

The suite skips gracefully when no Qt binding or no font stack is available, so
it runs unchanged on CI machines without a display.
