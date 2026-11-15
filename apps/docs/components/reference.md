# Component reference

Every public widget registers a component id, may expose Qt Designer
properties, and documents its variant vocabulary below. This page is generated
from the widget sources by `tools/generate_component_reference.py`; run that
script after changing a widget's properties.

Property columns show the Python property name; in Qt Designer the same value
appears with the same spelling.

## All widgets (66)

| Widget | Module | Component id | Properties | Variants |
|---|---|---|---|---|
| `Accordion` | `composites` | `accordion` | `exclusive` | — |
| `Alert` | `controls` | `alert` | `variant` | `default`, `destructive` |
| `AlertDialog` | `overlays` | `alert-dialog` | `title`, `description` | — |
| `AspectRatio` | `composites` | `aspect-ratio` | `ratio` | — |
| `Attachment` | `display` | `attachment` | — | — |
| `Avatar` | `display` | `avatar` | `fallback`, `avatarSize` | — |
| `Badge` | `controls` | `badge` | `variant` | `default`, `secondary`, `outline`, `destructive` |
| `Breadcrumb` | `navigation` | `breadcrumb` | `separator` | — |
| `Bubble` | `display` | `bubble` | `content`, `variant`, `alignment` | `default`, `secondary`, `outline` |
| `Button` | `button` | `button` | `variant`, `shadcnSize` | `default`, `destructive`, `outline`, `secondary`, `ghost`, `link` |
| `ButtonGroup` | `forms` | `button-group` | — | — |
| `Calendar` | `display` | `calendar` | — | — |
| `Card` | `card` | `card` | `elevated` | — |
| `Carousel` | `composites` | `carousel` | `wrap` | — |
| `Chart` | `display` | `chart` | `chartType`, `values`, `showGrid` | — |
| `Checkbox` | `controls` | `checkbox` | — | — |
| `Collapsible` | `composites` | `collapsible` | `title`, `expanded` | — |
| `Combobox` | `forms` | `combobox` | — | — |
| `Command` | `navigation` | `command` | — | — |
| `ContextMenu` | `navigation` | `context-menu` | — | — |
| `DataTable` | `display` | `data-table` | — | — |
| `DatePicker` | `forms` | `date-picker` | — | — |
| `Dialog` | `overlays` | `dialog` | `title`, `description` | — |
| `Direction` | `composites` | `direction` | `direction` | — |
| `Drawer` | `overlays` | `drawer` | `side`, `title`, `description` | — |
| `DropdownMenu` | `navigation` | `dropdown-menu` | — | — |
| `Empty` | `display` | `empty` | `title`, `description` | — |
| `Field` | `forms` | `field` | `labelText`, `description`, `error`, `required` | — |
| `HoverCard` | `overlays` | `hover-card` | — | — |
| `Input` | `input` | `input` | `invalid` | — |
| `InputGroup` | `forms` | `input-group` | `prefix`, `suffix` | — |
| `InputOTP` | `forms` | `input-otp` | `codeLength`, `value` | — |
| `Item` | `display` | `item` | `title`, `description` | — |
| `Kbd` | `display` | `kbd` | — | — |
| `Label` | `controls` | `label` | `variant` | `default`, `muted`, `lead`, `large`, `small`, `destructive` |
| `Marker` | `display` | `marker` | `variant` | `default`, `status`, `separator` |
| `Menubar` | `navigation` | `menubar` | — | — |
| `Message` | `display` | `message` | `author`, `content` | — |
| `MessageScroller` | `display` | `message-scroller` | — | — |
| `NativeSelect` | `forms` | `native-select` | — | — |
| `NavigationMenu` | `navigation` | `navigation-menu` | — | — |
| `Pagination` | `navigation` | `pagination` | `currentPage`, `pageCount` | — |
| `Popover` | `overlays` | `popover` | — | — |
| `Progress` | `controls` | `progress` | — | — |
| `RadioButton` | `controls` | `radio` | — | — |
| `RadioGroup` | `forms` | `radio-group` | `selectedValue` | — |
| `Resizable` | `composites` | `resizable` | — | — |
| `ScrollArea` | `composites` | `scroll-area` | — | — |
| `Select` | `controls` | `select` | — | — |
| `Separator` | `controls` | `separator` | `orientation` | — |
| `Sheet` | `overlays` | `sheet` | `side`, `title`, `description` | — |
| `Sidebar` | `composites` | `sidebar` | `side`, `collapsed` | — |
| `Skeleton` | `display` | `skeleton` | — | — |
| `Slider` | `controls` | `slider` | — | — |
| `Sonner` | `overlays` | `sonner` | — | — |
| `Spinner` | `display` | `spinner` | — | — |
| `Switch` | `controls` | `switch` | — | — |
| `Table` | `display` | `table` | — | — |
| `TabPane` | `controls` | `tab-pane` | — | — |
| `Tabs` | `controls` | `tabs` | — | — |
| `TextArea` | `controls` | `textarea` | `invalid` | — |
| `Toast` | `overlays` | `toast` | `variant`, `durationMs` | `default`, `success`, `destructive`, `warning` |
| `Toggle` | `forms` | `toggle` | `variant`, `shadcnSize` | `default`, `outline` |
| `ToggleGroup` | `forms` | `toggle-group` | `exclusive` | — |
| `Tooltip` | `overlays` | `tooltip` | — | — |
| `Typography` | `display` | `typography` | `level` | — |

## What each widget is for

- `AspectRatio` — A container that keeps its height derived from its current width.
- `Button` — QPushButton with shadcn variants and sizes.
- `Chart` — A lightweight, dependency-free line or bar chart.
- `Direction` — A container that applies left-to-right or right-to-left direction.
- `TabPane` — Chrome-style tab container with the complete ``QTabWidget`` API.
- `Typography` — shadcn typography presets exposed as a Designer-editable Qt widget.
