# making inset/offset CLI arguments

just some notes to get stuff straight in a rather larger codebase....

Sooo... The main problem is in this WIP:

```cpp

void
select_path_simplify(InkscapeApplication *app)
{
    auto selection = app->get_active_selection();
    selection->simplifyPaths();
}

void
select_path_inset(InkscapeApplication* app)
{
    auto selection = app->get_active_selection();

    selection->removeLPESRecursive(true);
    selection->unlinkRecursive(true);
    
    // Inset selected paths
    dt->getSelection()->removeLPESRecursive(true);
    dt->getSelection()->unlinkRecursive(true);
    sp_selected_path_inset(dt);
}

void
select_path_offset(InkscapeWindow* win)
{
    SPDesktop* dt = win->get_desktop();

    // Offset selected paths
    dt->getSelection()->removeLPESRecursive(true);
    dt->getSelection()->unlinkRecursive(true);
    sp_selected_path_offset(dt);
}
```

where we want things to take an `InkscapeApplication` in stead of `InkscapeWindow`, but of course that bubbles down all the way to [`sp_selected_path_do_offset`](./src/path/path-offset.cpp).

That function takes an `SPDesktop`, which would logically change to an [`Inkscape::Selection`](./src/selection.h), that is a parent of `ObjectSet`, so has a `desktop()` function for printing warnings [like this](./src/path/path-boolop.cpp):

```cpp
void Inkscape::ObjectSet::_pathBoolOp(BooleanOp bop, char const *icon_name, Inkscape::Util::Internal::ContextString description, bool skip_undo, bool silent)
{
    try {
        ObjectSet::_pathBoolOp(bop);
        if (!skip_undo) {
            DocumentUndo::done(document(), description, icon_name);
        }
    } catch (char const *msg) {
        if (!silent) {
            if (desktop()) {
                desktop()->messageStack()->flash(ERROR_MESSAGE, msg);
            } else {
                g_printerr("%s\n", msg);
            }
        }
    }
}
```

ok, so that should do the printing, maybe we'll get stuck somewhere else earlier...

## Selection->document() safety?

So InkscapeApplication has `get_active_document`, returning a document and `get_active_selection`, returning a selection, but I'm not sure if `get_active_selection()->document()` will not be NULL...
maybe it's better to send a document down, because that's sort of known to "have a selection", whereas selections don't always have documents...

I tried that and got empty selections, so that's sad...
also no popup windows, but idk how to get those anyways
