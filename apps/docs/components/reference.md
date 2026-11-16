# Component reference

Every public widget registers a component id, may expose Qt Designer
properties, and documents its variant vocabulary below. This page is generated
from the widget sources by `tools/generate_component_reference.py`; run that
script after changing a widget's properties.

Property columns show the Python property name; in Qt Designer the same value
appears with the same spelling. The C++ column names the class that carries the
same component id in the CMake package, and the script fails when a Python
widget has no C++ counterpart or the other way round.

## All widgets (66)

| Widget | Module | Component id | C++ class | Properties | Variants |
|---|---|---|---|---|---|
| `Accordion` | `composites` | `accordion` | `ShadcnAccordion` | `exclusive` | — |
| `Alert` | `controls` | `alert` | `ShadcnAlert` | `variant` | `default`, `destructive` |
| `AlertDialog` | `overlays` | `alert-dialog` | `ShadcnAlertDialog` | `title`, `description` | — |
| `AspectRatio` | `composites` | `aspect-ratio` | `ShadcnAspectRatio` | `ratio` | — |
| `Attachment` | `display` | `attachment` | `ShadcnAttachment` | — | — |
| `Avatar` | `display` | `avatar` | `ShadcnAvatar` | `fallback`, `avatarSize` | — |
| `Badge` | `controls` | `badge` | `ShadcnBadge` | `variant` | `default`, `secondary`, `outline`, `destructive` |
| `Breadcrumb` | `navigation` | `breadcrumb` | `ShadcnBreadcrumb` | `separator` | — |
| `Bubble` | `display` | `bubble` | `ShadcnBubble` | `content`, `variant`, `alignment` | `default`, `secondary`, `outline` |
| `Button` | `button` | `button` | `ShadcnPushButton` | `variant`, `shadcnSize` | `default`, `destructive`, `outline`, `secondary`, `ghost`, `link` |
| `ButtonGroup` | `forms` | `button-group` | `ShadcnButtonGroup` | — | — |
| `Calendar` | `display` | `calendar` | `ShadcnCalendar` | — | — |
| `Card` | `card` | `card` | `ShadcnCard` | `elevated` | — |
| `Carousel` | `composites` | `carousel` | `ShadcnCarousel` | `wrap` | — |
| `Chart` | `display` | `chart` | `ShadcnChart` | `chartType`, `values`, `showGrid` | — |
| `Checkbox` | `controls` | `checkbox` | `ShadcnCheckbox` | — | — |
| `Collapsible` | `composites` | `collapsible` | `ShadcnCollapsible` | `title`, `expanded` | — |
| `Combobox` | `forms` | `combobox` | `ShadcnCombobox` | — | — |
| `Command` | `navigation` | `command` | `ShadcnCommand` | — | — |
| `ContextMenu` | `navigation` | `context-menu` | `ShadcnContextMenu` | — | — |
| `DataTable` | `display` | `data-table` | `ShadcnDataTable` | — | — |
| `DatePicker` | `forms` | `date-picker` | `ShadcnDatePicker` | — | — |
| `Dialog` | `overlays` | `dialog` | `ShadcnDialog` | `title`, `description` | — |
| `Direction` | `composites` | `direction` | `ShadcnDirection` | `direction` | — |
| `Drawer` | `overlays` | `drawer` | `ShadcnDrawer` | `side`, `title`, `description` | — |
| `DropdownMenu` | `navigation` | `dropdown-menu` | `ShadcnDropdownMenu` | — | — |
| `Empty` | `display` | `empty` | `ShadcnEmpty` | `title`, `description` | — |
| `Field` | `forms` | `field` | `ShadcnField` | `labelText`, `description`, `error`, `required` | — |
| `HoverCard` | `overlays` | `hover-card` | `ShadcnHoverCard` | — | — |
| `Input` | `input` | `input` | `ShadcnInput` | `invalid` | — |
| `InputGroup` | `forms` | `input-group` | `ShadcnInputGroup` | `prefix`, `suffix` | — |
| `InputOTP` | `forms` | `input-otp` | `ShadcnInputOTP` | `codeLength`, `value` | — |
| `Item` | `display` | `item` | `ShadcnItem` | `title`, `description` | — |
| `Kbd` | `display` | `kbd` | `ShadcnKbd` | — | — |
| `Label` | `controls` | `label` | `ShadcnLabel` | `variant` | `default`, `muted`, `lead`, `large`, `small`, `destructive` |
| `Marker` | `display` | `marker` | `ShadcnMarker` | `variant` | `default`, `status`, `separator` |
| `Menubar` | `navigation` | `menubar` | `ShadcnMenubar` | — | — |
| `Message` | `display` | `message` | `ShadcnMessage` | `author`, `content` | — |
| `MessageScroller` | `display` | `message-scroller` | `ShadcnMessageScroller` | — | — |
| `NativeSelect` | `forms` | `native-select` | `ShadcnNativeSelect` | — | — |
| `NavigationMenu` | `navigation` | `navigation-menu` | `ShadcnNavigationMenu` | — | — |
| `Pagination` | `navigation` | `pagination` | `ShadcnPagination` | `currentPage`, `pageCount` | — |
| `Popover` | `overlays` | `popover` | `ShadcnPopover` | — | — |
| `Progress` | `controls` | `progress` | `ShadcnProgress` | — | — |
| `RadioButton` | `controls` | `radio` | `ShadcnRadioButton` | — | — |
| `RadioGroup` | `forms` | `radio-group` | `ShadcnRadioGroup` | `selectedValue` | — |
| `Resizable` | `composites` | `resizable` | `ShadcnResizable` | — | — |
| `ScrollArea` | `composites` | `scroll-area` | `ShadcnScrollArea` | — | — |
| `Select` | `controls` | `select` | `ShadcnSelect` | — | — |
| `Separator` | `controls` | `separator` | `ShadcnSeparator` | `orientation` | — |
| `Sheet` | `overlays` | `sheet` | `ShadcnSheet` | `side`, `title`, `description` | — |
| `Sidebar` | `composites` | `sidebar` | `ShadcnSidebar` | `side`, `collapsed` | — |
| `Skeleton` | `display` | `skeleton` | `ShadcnSkeleton` | — | — |
| `Slider` | `controls` | `slider` | `ShadcnSlider` | — | — |
| `Sonner` | `overlays` | `sonner` | `ShadcnSonner` | — | — |
| `Spinner` | `display` | `spinner` | `ShadcnSpinner` | — | — |
| `Switch` | `controls` | `switch` | `ShadcnSwitch` | — | — |
| `Table` | `display` | `table` | `ShadcnTable` | — | — |
| `TabPane` | `controls` | `tab-pane` | `ShadcnTabPane` | — | — |
| `Tabs` | `controls` | `tabs` | `ShadcnTabs` | — | — |
| `TextArea` | `controls` | `textarea` | `ShadcnTextArea` | `invalid` | — |
| `Toast` | `overlays` | `toast` | `ShadcnToast` | `variant`, `durationMs` | `default`, `success`, `destructive`, `warning` |
| `Toggle` | `forms` | `toggle` | `ShadcnToggle` | `variant`, `shadcnSize` | `default`, `outline` |
| `ToggleGroup` | `forms` | `toggle-group` | `ShadcnToggleGroup` | `exclusive` | — |
| `Tooltip` | `overlays` | `tooltip` | `ShadcnTooltip` | — | — |
| `Typography` | `display` | `typography` | `ShadcnTypography` | `level` | — |

## What each widget is for

- `AspectRatio` — A container that keeps its height derived from its current width.
- `Button` — QPushButton with shadcn variants and sizes.
- `Chart` — A lightweight, dependency-free line or bar chart.
- `Direction` — A container that applies left-to-right or right-to-left direction.
- `TabPane` — Chrome-style tab container with the complete ``QTabWidget`` API.
- `Typography` — shadcn typography presets exposed as a Designer-editable Qt widget.
