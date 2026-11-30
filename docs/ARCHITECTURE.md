# Reusable native ribbon: initial design scope

Status: initial native slice implemented; see [API](../API.md) and
[module/build guide](DEVELOPMENT.md). The owner created
this repository for a Word-like ribbon reusable outside Typelior. Keep the existing
root LGPL license; do not copy proprietary Office artwork or require a proprietary
toolkit. Reusing explicitly licensed open-source artwork is allowed with attribution.

## Responsibilities and ownership

Use ordinary FLTK parenting/callbacks. The ribbon composes pages, labeled groups
and existing controls; the parent owns heap widgets. No second widget owner,
document engine, command framework or application-specific formatting model belongs
in this library. Applications provide labels, shortcuts, tooltips, icons, callbacks
and current enabled/checked/value state. Document commands and undo remain external.

Typelior binds ribbon actions to the same commands as its menus/shortcuts and
refreshes control state from the active writer view/document. Writer's engine has
no dependency on the ribbon. Contextual tools follow selection type (text, table,
picture, text box) through host-controlled page/group visibility, without teaching
the reusable library those document types. The host owns localization/theme and
window persistence policy.

## Make or Reuse Open Source direction

Reuse FLTK's native buttons, inputs, choices, groups, focus and event loop. Inspect
fltk-toolbar's SvgButton/image ownership and reuse it where suitable instead of
duplicating SVG handling. Its one-row toolbar layout is not itself the complete
ribbon layout: small-button rows and large-button groups need concrete measured
layout behavior. Keep CSS optional so the native component builds independently;
an integration example can apply fltk-css Office-like light/dark templates.

No additional GUI framework, browser, service or commercial control is required.
The implemented dependency/API/packaging decision and source inspection are recorded
in [ADR-001](adr/001-native-composition.md). FLTK remains the only required dependency.

## First buildable slice and acceptance

Start with a native ribbon, two pages, labeled groups and ordinary/small/large
controls. Demonstrate callbacks and enabled/toggle states without an editor. Add
responsive group layout/overflow and a collapsed mode without inaccessible hidden
commands. Keyboard page navigation, focus order and host-provided key tips require
explicit interaction tests; native accessibility must be qualified, not assumed.

Every maintained source/build/theme file needs an adjacent design. Document the
actual public API, parenting, label/icon lifetimes, failure behavior and resize
chain. Test Windows native construction/destruction, resizing, page switching,
callbacks, focus and installed-package consumption before Typelior adoption.
Do not claim other platforms or full Office-equivalent accessibility until tested.

## Initial Typelior application mapping

Implemented: Home provides history/clipboard/paragraph formatting, Insert provides
table insertion, View provides zoom/window/theme actions and contextual Table tools
provides reversible deletion. Remaining planned mapping: Insert images,
text boxes, bookmarks, links and fields; Layout page/section settings and
wrap/position tools; References covers notes/captions/cross-references/TOC; Review
covers comments and tracked changes. These are application page definitions, not
built-in categories hardcoded into the generic library. Unsupported engine actions
must not appear to work merely because a ribbon control exists.

## Broader insertion and formatting reference (2026-11-30)

Typelior's [capability map](../../typelior/docs/INTERFACE-CAPABILITIES.md) records
the owner's Insert/Table Design/Table Layout reference scope. Planned reusable
interaction includes dropdown/split-button composition, a dimension-grid picker,
galleries and property controls. Prefer existing native/open-source controls and
document concrete packaging/API decisions before adding new widget code. Keep
dimension preview/cancel separate from a host's single authored commit.

The component does not own table spans, border/shading styles, document style
inheritance or editor structural selection. Those belong to engine/viewport/host
boundaries. Contextual Table Design/Layout pages are host definitions to introduce
when supported commands become available. The broader insertion scope remains planned. The following foundation delivery
implements concrete composition controls without claiming document-model support.

## Implemented ribbon foundation (2026-11-30)

Column derives one/two/three-row placement; Group derives expanded widths and offers
a caption launcher. SplitButton keeps a host action and separate native menu arrow.
Gallery owns native preview buttons with horizontal overflow. Page compact priorities
keep commands reachable in a narrow window; each trigger opens the same real group
in a bounded modal panel. Close/Escape restore ownership and values. No duplicated
control/command state or global event-dispatch replacement is introduced.

[ADR-002](adr/002-ribbon-foundation.md) records source-level reuse decisions and
why fltk-cell is not a layout dependency. Typelior reuses fltk-toolbar SVG rendering,
CSS-aware native controls and a pinned MIT Fluent System Icons subset; these are
host dependencies, not new ribbon dependencies. Modeless outside-click panel
cancellation, key tips, richer previews and Office-complete accessibility remain
future work. Native source/installed contracts and actual app captures qualify
current Windows behavior; no other-platform parity is claimed.

## Flat previews and expanded gallery (2026-11-30)

Gallery now composes a scroll strip and stationary previous/next/expand arrows.
GalleryItem retains native activation but paints independent formatted sample and
caption regions, with flat hover/selection frames. The same items move into a
screen-bounded grid when expanded. Keyboard focus movement is not a command;
Enter/Space activates, Escape/outside click dismisses without a command. A scoped
pre-dispatch adapter preserves native focus while providing outside dismissal and
chains/restores the host. See [ADR-003](adr/003-preview-gallery.md) for contracts,
source inspection, 0.2 migration and explicit limitations.
