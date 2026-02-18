"""
Earless Editor: level editor for save_as's SRB1 recreation
Based off of a 'level editor base' I made 3 billion years ago
"""
import json
from pathlib import Path
from tkinter import (
    Tk,
    Frame,
    Canvas,
    Scrollbar,
    Menu,
    filedialog,
    messagebox,
    BOTH,
    YES,
    RIGHT,
    LEFT,
    Y,
    X,
    N,
    S,
    E,
    W,
    NW,
    BOTTOM,
)
from PIL import Image, ImageTk


# Background color for the main canvas
CANVAS_BG = "#ffffff"
# Step size for arrow-key moves (pixels)
ARROW_STEP = 8


def load_png(path: Path) -> Image.Image:
    """Load a PNG and convert to RGBA for consistent display."""
    img = Image.open(path).convert("RGBA")
    return img


def paste_on_white(img: Image.Image) -> Image.Image:
    """Composite image onto white background (handles transparency)."""
    if img.mode != "RGBA":
        return img
    white = Image.new("RGBA", img.size, (255, 255, 255, 255))
    return Image.alpha_composite(white, img).convert("RGB")


class EarlessEditor:
    def __init__(self):
        self.root = Tk()
        self.root.title("Earless Editor")
        self.root.geometry("640x480")
        self.root.minsize(640, 480)

        # Keep references so images are not garbage-collected
        self._photo_refs: list = []
        self._images: list[tuple[Image.Image, Path | None]] = []  # (PIL Image, source path or None)
        # Canvas items: list of {"photo", "image_id", "text_id", "x", "y"}
        self._image_slots: list[dict] = []
        self._selected_index: int | None = None
        self._drag_start_x: int = 0
        self._drag_start_y: int = 0
        self._slot_start_x: int = 0
        self._slot_start_y: int = 0

        self._build_ui()
        self._build_menu()
        self.root.protocol("WM_DELETE_WINDOW", self._on_close)
        self.root.mainloop()

    def _build_ui(self):
        main = Frame(self.root, padx=8, pady=8)
        main.pack(fill=BOTH, expand=YES)

        canvas_frame = Frame(main)
        canvas_frame.pack(fill=BOTH, expand=YES)

        self.canvas = Canvas(
            canvas_frame,
            bg=CANVAS_BG,
            highlightthickness=0,
        )
        vbar = Scrollbar(canvas_frame, orient="vertical", command=self.canvas.yview)
        hbar = Scrollbar(canvas_frame, orient="horizontal", command=self.canvas.xview)
        self.canvas.configure(yscrollcommand=vbar.set, xscrollcommand=hbar.set)

        vbar.pack(side=RIGHT, fill=Y)
        hbar.pack(side=BOTTOM, fill=X)
        self.canvas.pack(side=LEFT, fill=BOTH, expand=YES)

        self.canvas.bind("<Button-1>", self._on_canvas_click)
        self.canvas.bind("<B1-Motion>", self._on_canvas_drag)
        self.canvas.bind("<ButtonRelease-1>", self._on_canvas_release)
        for key in ("<Left>", "<Right>", "<Up>", "<Down>"):
            self.canvas.bind(key, self._on_arrow_key)
        self.canvas.bind("<Configure>", self._update_scroll_region)
        self.canvas.focus_set()

    def _update_scroll_region(self, _event=None):
        self.canvas.configure(scrollregion=self.canvas.bbox("all"))

    def _position_text(self, x: int, y: int) -> str:
        return f"({x}, {y})"

    def _update_slot_position(self, idx: int, x: int, y: int):
        """Move canvas items for slot idx to (x, y) and update position label."""
        slot = self._image_slots[idx]
        slot["x"], slot["y"] = x, y
        self.canvas.coords(slot["image_id"], x, y)
        # Position label at top-left of image
        self.canvas.coords(slot["text_id"], x + 4, y + 4)
        self.canvas.itemconfig(slot["text_id"], text=self._position_text(x, y))

    def _on_canvas_click(self, event):
        self.canvas.focus_set()
        x, y = self.canvas.canvasx(event.x), self.canvas.canvasy(event.y)
        # Find topmost image under cursor (reverse order so last = topmost)
        for i in range(len(self._image_slots) - 1, -1, -1):
            slot = self._image_slots[i]
            xi, yi = slot["x"], slot["y"]
            if slot.get("width") and slot.get("height"):
                if xi <= x < xi + slot["width"] and yi <= y < yi + slot["height"]:
                    self._selected_index = i
                    self._drag_start_x, self._drag_start_y = x, y
                    self._slot_start_x, self._slot_start_y = xi, yi
                    return
        self._selected_index = None

    def _on_canvas_drag(self, event):
        if self._selected_index is None:
            return
        x = self.canvas.canvasx(event.x)
        y = self.canvas.canvasy(event.y)
        dx = x - self._drag_start_x
        dy = y - self._drag_start_y
        new_x = self._slot_start_x + dx
        new_y = self._slot_start_y + dy
        self._update_slot_position(self._selected_index, int(new_x), int(new_y))
        self._drag_start_x, self._drag_start_y = x, y
        self._slot_start_x = self._image_slots[self._selected_index]["x"]
        self._slot_start_y = self._image_slots[self._selected_index]["y"]
        self._update_scroll_region()

    def _on_canvas_release(self, _event=None):
        self._selected_index = None

    def _on_arrow_key(self, event):
        if self._selected_index is None and self._image_slots:
            self._selected_index = 0
        if self._selected_index is None:
            return
        slot = self._image_slots[self._selected_index]
        x, y = slot["x"], slot["y"]
        step = ARROW_STEP
        if event.keysym == "Left":
            x -= step
        elif event.keysym == "Right":
            x += step
        elif event.keysym == "Up":
            y -= step
        elif event.keysym == "Down":
            y += step
        self._update_slot_position(self._selected_index, x, y)
        self._update_scroll_region()

    def _build_menu(self):
        menubar = Menu(self.root)
        self.root.config(menu=menubar)

        file_menu = Menu(menubar, tearoff=0)
        menubar.add_cascade(label="File", menu=file_menu)
        file_menu.add_command(label="Open PNG(s)...", command=self._open_pngs)
        file_menu.add_separator()
        file_menu.add_command(label="Open level...", command=self._open_set)
        file_menu.add_command(label="Save level...", command=self._save_set)
        file_menu.add_separator()
        file_menu.add_command(label="Clear all", command=self._clear_all)
        file_menu.add_command(label="Exit", command=self._on_close)

    def _clear_all(self):
        for slot in self._image_slots:
            self.canvas.delete(slot["image_id"])
            self.canvas.delete(slot["text_id"])
        self._image_slots.clear()
        self._photo_refs.clear()
        self._images.clear()
        self._selected_index = None
        self._update_scroll_region()

    def _open_pngs(self):
        paths = filedialog.askopenfilenames(
            title="Select PNG files",
            filetypes=[("PNG images", "*.png"), ("All files", "*.*")],
        )
        if not paths:
            return
        for p in paths:
            self._add_image(Path(p))

    def _add_image(self, path: Path):
        try:
            img = load_png(path)
        except Exception as e:
            messagebox.showerror("Open PNG", f"Could not open {path.name}:\n{e}")
            return
        self._images.append((img, path))
        self._place_image(img)

    def _default_placement(self) -> tuple[int, int]:
        """Default (x, y) for the next image so it doesn't overlap previous ones."""
        if not self._image_slots:
            return (20, 20)
        last = self._image_slots[-1]
        return (last["x"] + 30, last["y"] + 30)

    def _place_image(self, img: Image.Image, x: int | None = None, y: int | None = None, max_height: int = 280):
        """Add one image to the canvas at (x,y) with position label at top-left."""
        display = paste_on_white(img)
        w, h = display.size
        if h > max_height:
            ratio = max_height / h
            nw, nh = int(w * ratio), max_height
            display = display.resize((nw, nh), Image.Resampling.LANCZOS)
        w, h = display.size
        photo = ImageTk.PhotoImage(display)
        self._photo_refs.append(photo)

        if x is None or y is None:
            x, y = self._default_placement()
        pos_text = self._position_text(x, y)
        image_id = self.canvas.create_image(x, y, image=photo, anchor=NW)
        text_id = self.canvas.create_text(
            x + 4, y + 4, text=pos_text, anchor=NW, fill="#333", font=("Segoe UI", 9)
        )
        self._image_slots.append({
            "photo": photo,
            "image_id": image_id,
            "text_id": text_id,
            "x": x,
            "y": y,
            "width": w,
            "height": h,
        })
        self._update_scroll_region()

    def _open_set(self):
        path = filedialog.askopenfilename(
            title="Open level",
            filetypes=[("Earless Editor level", "*.eel"), ("All files", "*.*")],
        )
        if not path:
            return
        self._load_set(Path(path))

    def _load_set(self, set_path: Path):
        try:
            manifest_data = set_path.read_text(encoding="utf-8")
            manifest = json.loads(manifest_data)
            paths = manifest.get("paths", [])
            positions = manifest.get("positions", [])
            set_dir = set_path.resolve().parent
            failed = []
            for i, path_str in enumerate(paths):
                p = Path(path_str)
                if not p.is_absolute():
                    p = set_dir / p  # relative to .pngset file
                if not p.exists():
                    failed.append(path_str)
                    continue
                try:
                    img = load_png(p)
                except Exception as e:
                    failed.append(f"{path_str}: {e}")
                    continue
                self._images.append((img, p))
                pos = positions[i] if i < len(positions) else None
                x = pos[0] if pos else None
                y = pos[1] if pos else None
                self._place_image(img, x=x, y=y)
            if failed:
                messagebox.showwarning(
                    "Open level",
                    f"Could not load {len(failed)} image(s):\n" + "\n".join(failed[:5])
                    + ("\n..." if len(failed) > 5 else ""),
                )
        except Exception as e:
            messagebox.showerror("Open level", f"Could not open level:\n{e}")

    def _save_set(self):
        if not self._images:
            messagebox.showinfo("Save level", "No images to save. Open some PNGs first.")
            return
        # Only include images that have a file path
        paths = []
        positions = []
        for i, (_, img_path) in enumerate(self._images):
            if img_path is not None:
                paths.append(str(img_path.resolve()))
                positions.append([self._image_slots[i]["x"], self._image_slots[i]["y"]])
        if not paths:
            messagebox.showerror(
                "Save level",
                "No images have file paths (e.g. opened from an old set). "
                "Open PNGs from files first, then save set.",
            )
            return
        if len(paths) < len(self._images):
            messagebox.showwarning(
                "Save Level",
                f"{len(self._images) - len(paths)} image(s) have no file path and will be omitted.",
            )
        path = filedialog.asksaveasfilename(
            title="Save level",
            defaultextension=".eel",
            filetypes=[("Earless Editor Level", "*.eel"), ("All files", "*.*")],
        )
        if not path:
            return
        self._write_set(Path(path), paths, positions)

    def _write_set(self, path: Path, paths: list[str], positions: list[list[int]]):
        try:
            manifest = {"paths": paths, "positions": positions}
            path.write_text(json.dumps(manifest, indent=2), encoding="utf-8")
            messagebox.showinfo("Save set", f"Saved to {path.name}")
        except Exception as e:
            messagebox.showerror("Save set", f"Could not save:\n{e}")

    def _on_close(self):
        self.root.quit()
        self.root.destroy()


if __name__ == "__main__":
    EarlessEditor()
