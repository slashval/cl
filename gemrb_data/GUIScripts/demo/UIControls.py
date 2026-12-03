# UIControls.py — Array-driven UI registry and dynamic accessor namespace (`Btn.SetVisible.Guide(True)`, etc.).

from GUIDefines import *


class _MethodTargetProxy:
	"""Resolves `<Registry>.<Method>.<WidgetKey>(*args, **kwargs)` at runtime."""

	def __init__(self, registry, method_name):
		self._registry = registry
		self._method_name = method_name

	def __getattr__(self, widget_key):
		ctrl = self._registry.get(widget_key)
		if ctrl is None:
			return lambda *_a, **_kw: None
		fn = getattr(ctrl, self._method_name, None)
		if fn is None:
			return lambda *_a, **_kw: None
		if self._method_name == "SetVisible":
			def _set_vis(visible, _ctrl=ctrl, _fn=fn):
				_fn(visible)
				if hasattr(_ctrl, "Flags"):
					try:
						fl = int(getattr(_ctrl, "Flags") or 0)
						_ctrl.Flags = (fl & ~IE_GUI_VIEW_INVISIBLE) if visible else (fl | IE_GUI_VIEW_INVISIBLE)
					except Exception:
						pass
			return _set_vis
		return fn

	def __call__(self, widget_key, *args, **kwargs):
		return getattr(self, widget_key)(*args, **kwargs)


class ControlRegistry:
	"""Named runtime registry supporting `Btn.<Method>.<Key>(...)` and `Btn.<Key>`."""

	def __init__(self, kind="Button"):
		self._kind = kind
		self._items = {}
		self._order = []

	def register(self, key, control):
		if control is None or not key:
			return control
		if key not in self._items:
			self._order.append(key)
		self._items[key] = control
		return control

	def get(self, key):
		if key in self._items:
			return self._items[key]
		low = str(key).lower()
		for k, v in self._items.items():
			if k.lower() == low:
				return v
		return None

	def unregister(self, key):
		self._items.pop(key, None)
		if key in self._order:
			self._order.remove(key)

	def keys(self):
		return list(self._order)

	def apply_all(self, method_name, *args, **kwargs):
		for key in list(self._order):
			ctrl = self._items.get(key)
			if ctrl is not None and hasattr(ctrl, method_name):
				getattr(ctrl, method_name)(*args, **kwargs)

	def __getattr__(self, name):
		if name.startswith("_"):
			raise AttributeError(name)
		if name in self._items:
			return self._items[name]
		return _MethodTargetProxy(self, name)


Btn = ControlRegistry("Button")
Lbl = ControlRegistry("Label")


def apply_button_style(btn, text, bg=None, fg=None):
	if bg is None:
		bg = {"r": 32, "g": 42, "b": 56, "a": 240}
	if fg is None:
		fg = {"r": 225, "g": 240, "b": 255, "a": 255}
	btn.SetFlags(IE_GUI_BUTTON_NO_IMAGE | IE_GUI_BUTTON_NORMAL, OP_SET)
	btn.SetFlags(IE_GUI_BUTTON_CAPS, OP_NAND)
	btn.SetBackground(bg)
	btn.SetColor(fg, 0)
	btn.SetText(text)


def build_buttons_from_array(window, ui_section, button_defs, registry=None):
	"""Instantiate and register an ordered list of button definition dicts at runtime."""
	reg = registry or Btn
	created = {}
	for spec in button_defs:
		key = spec["key"]
		cid = int(spec["id"])
		cfg_key = spec.get("config_key")
		bcfg = (ui_section.get(cfg_key) or {}) if (ui_section and cfg_key) else {}

		if spec.get("existing"):
			btn = window.GetControl(cid)
			if not btn:
				continue
			if "text" in spec or cfg_key:
				btn.SetText(bcfg.get("label") or spec.get("default_label") or "")
		else:
			x = int(bcfg.get("x", spec.get("x", 0)))
			y = int(bcfg.get("y", spec.get("y", 0)))
			w = int(bcfg.get("w", spec.get("w", 120)))
			h = int(bcfg.get("h", spec.get("h", 28)))
			btn = window.CreateButton(cid, x, y, w, h)
			if spec.get("styled", True):
				bg = {
					"r": int(bcfg.get("bg_r", spec.get("bg_r", 32))),
					"g": int(bcfg.get("bg_g", spec.get("bg_g", 42))),
					"b": int(bcfg.get("bg_b", spec.get("bg_b", 56))),
					"a": int(spec.get("bg_a", 240)),
				}
				fg = {
					"r": int(bcfg.get("text_r", spec.get("text_r", 225))),
					"g": int(bcfg.get("text_g", spec.get("text_g", 240))),
					"b": int(bcfg.get("text_b", spec.get("text_b", 255))),
					"a": 255,
				}
				lbl = bcfg.get("label") or spec.get("default_label") or key
				apply_button_style(btn, lbl, bg, fg)
			elif spec.get("default_label"):
				btn.SetText(bcfg.get("label") or spec["default_label"])

		if spec.get("anim"):
			anim, seq, mode = spec["anim"]
			btn.SetAnimation(anim, seq, mode)
		if "flags_set" in spec:
			btn.SetFlags(spec["flags_set"], OP_OR if spec.get("flags_or") else OP_SET)
		if "state" in spec:
			btn.SetState(spec["state"])
		if spec.get("on_press"):
			btn.OnPress(spec["on_press"])
		if spec.get("hotkey"):
			btn.SetHotKey(spec["hotkey"], 0, False)
		if spec.get("default"):
			btn.MakeDefault(True)
		if spec.get("escape"):
			btn.MakeEscape()

		visible = bool(bcfg.get("visible", spec.get("visible", True)))
		reg.register(key, btn)
		getattr(reg.SetVisible, key)(visible)
		created[key] = btn
	return created


def build_labels_from_array(window, ui_section, label_defs, registry=None):
	"""Instantiate and register an ordered list of label definition dicts at runtime."""
	reg = registry or Lbl
	created = {}
	for spec in label_defs:
		key = spec["key"]
		cid = int(spec["id"])
		cfg_key = spec.get("config_key")
		lcfg = (ui_section.get(cfg_key) or {}) if (ui_section and cfg_key) else {}

		if spec.get("existing"):
			lbl = window.GetControl(cid)
			if not lbl:
				continue
			if spec.get("text") is not None:
				lbl.SetText(spec["text"])
		else:
			x = int(lcfg.get("x", spec.get("x", 0)))
			y = int(lcfg.get("y", spec.get("y", 0)))
			w = int(lcfg.get("w", spec.get("w", 200)))
			h = int(lcfg.get("h", spec.get("h", 24)))
			font = spec.get("font", "NORMAL")
			align = int(spec.get("align", IE_FONT_ALIGN_LEFT | IE_FONT_SINGLE_LINE))
			text = spec.get("text", "")
			lbl = window.CreateLabel(cid, x, y, w, h, font, text, align)
			lbl.SetFlags(int(spec.get("flags_or", IE_GUI_LABEL_USE_COLOR)), OP_OR)
			lbl.SetColor({
				"r": int(lcfg.get("text_r", spec.get("text_r", 230))),
				"g": int(lcfg.get("text_g", spec.get("text_g", 240))),
				"b": int(lcfg.get("text_b", spec.get("text_b", 250))),
				"a": 255,
			})

		visible = bool(lcfg.get("visible", spec.get("visible", True)))
		reg.register(key, lbl)
		getattr(reg.SetVisible, key)(visible)
		created[key] = lbl
	return created
