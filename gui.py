import tkinter as tk
import subprocess

# -------------------------------
# COLORS (Peach Premium Theme)
# -------------------------------
BG = "#FFF5F0"
CARD = "#FFE0D6"
ACCENT = "#FF8A65"
ACCENT_HOVER = "#FF7043"
ACCENT_PRESS = "#E64A19"
TEXT = "#4E342E"

# -------------------------------
# Run backend
# -------------------------------
def run_command(cmd):
    try:
        result = subprocess.run(cmd, capture_output=True, text=True)

        output_box.config(state="normal")
        output_box.delete(1.0, tk.END)
        output_box.insert(tk.END, result.stdout)
        output_box.config(state="disabled")

    except Exception as e:
        output_box.config(state="normal")
        output_box.insert(tk.END, str(e))
        output_box.config(state="disabled")

# -------------------------------
# Actions
# -------------------------------
def play_song():
    selected = song_list.curselection()
    if not selected:
        return
    run_command(["CacheTune.exe", "play", str(selected[0])])

def show_cache():
    run_command(["CacheTune.exe", "cache"])

def run_demo():
    run_command(["CacheTune.exe", "demo"])

# -------------------------------
# Rounded Card
# -------------------------------
def create_card(parent, x, y, w, h):
    canvas = tk.Canvas(parent, width=w, height=h, bg=BG, highlightthickness=0)
    canvas.place(x=x, y=y)

    r = 25

    canvas.create_rectangle(r, 0, w-r, h, fill=CARD, outline="")
    canvas.create_rectangle(0, r, w, h-r, fill=CARD, outline="")

    canvas.create_oval(0, 0, r*2, r*2, fill=CARD, outline="")
    canvas.create_oval(w-r*2, 0, w, r*2, fill=CARD, outline="")
    canvas.create_oval(0, h-r*2, r*2, h, fill=CARD, outline="")
    canvas.create_oval(w-r*2, h-r*2, w, h, fill=CARD, outline="")

# -------------------------------
# Rounded Button Class (FIXED)
# -------------------------------
class RoundedButton:
    def __init__(self, parent, text, command, x, y, width=140, height=40):
        self.canvas = tk.Canvas(parent, width=width, height=height,
                                bg=BG, highlightthickness=0)
        self.canvas.place(x=x, y=y)

        self.command = command
        self.width = width
        self.height = height
        self.radius = 20
        self.text_value = text

        self.draw(ACCENT)

        # Events
        self.canvas.bind("<Enter>", self.hover)
        self.canvas.bind("<Leave>", self.leave)
        self.canvas.bind("<Button-1>", self.press)
        self.canvas.bind("<ButtonRelease-1>", self.release)

    def draw(self, color):
        self.canvas.delete("all")
        r = self.radius
        w = self.width
        h = self.height

        # Rounded rectangle
        self.canvas.create_rectangle(r, 0, w-r, h, fill=color, outline="")
        self.canvas.create_rectangle(0, r, w, h-r, fill=color, outline="")

        self.canvas.create_oval(0, 0, r*2, r*2, fill=color, outline="")
        self.canvas.create_oval(w-r*2, 0, w, r*2, fill=color, outline="")
        self.canvas.create_oval(0, h-r*2, r*2, h, fill=color, outline="")
        self.canvas.create_oval(w-r*2, h-r*2, w, h, fill=color, outline="")

        # Text
        self.canvas.create_text(w//2, h//2,
                                text=self.text_value,
                                fill="white",
                                font=("Segoe UI", 10, "bold"))

    def hover(self, e):
        self.draw(ACCENT_HOVER)

    def leave(self, e):
        self.draw(ACCENT)

    def press(self, e):
        self.draw(ACCENT_PRESS)

    def release(self, e):
        self.draw(ACCENT_HOVER)
        self.command()

# -------------------------------
# MAIN WINDOW
# -------------------------------
root = tk.Tk()
root.title("CacheTune 🎵")
root.geometry("900x520")
root.configure(bg=BG)

# Title
tk.Label(root, text="CacheTune Music System",
         bg=BG, fg=TEXT,
         font=("Segoe UI", 20, "bold")).pack(pady=10)

# Cards
create_card(root, 30, 80, 300, 380)
create_card(root, 350, 80, 500, 380)

# -------------------------------
# Song List
# -------------------------------
song_list = tk.Listbox(root,
                       bg="white", fg=TEXT,
                       font=("Segoe UI", 10),
                       selectbackground=ACCENT,
                       relief="flat")

song_list.place(x=60, y=130, width=240, height=300)

songs = [
    "Blinding Lights - The Weeknd",
    "Levitating - Dua Lipa",
    "Peaches - Justin Bieber",
    "Stay - The Kid LAROI",
    "Heat Waves - Glass Animals",
    "Save Your Tears - The Weeknd",
    "Industry Baby - Lil Nas X",
    "Kiss Me More - Doja Cat",
    "Good 4 U - Olivia Rodrigo",
    "Montero - Lil Nas X",
    "Watermelon Sugar - Harry Styles",
    "Deja Vu - Olivia Rodrigo",
    "Drivers License - Olivia Rodrigo",
    "Positions - Ariana Grande",
    "As It Was - Harry Styles"
]

for s in songs:
    song_list.insert(tk.END, s)

tk.Label(root, text="Songs",
         bg=CARD, fg=TEXT,
         font=("Segoe UI", 12, "bold")).place(x=60, y=95)

# -------------------------------
# Rounded Buttons
# -------------------------------
RoundedButton(root, "▶ Play", play_song, 400, 120)
RoundedButton(root, "📦 Cache", show_cache, 560, 120)
RoundedButton(root, "🔥 Demo", run_demo, 480, 180)

# -------------------------------
# Output Box
# -------------------------------
output_box = tk.Text(root,
                     bg="white", fg=TEXT,
                     font=("Consolas", 10),
                     relief="flat")

output_box.place(x=380, y=240, width=440, height=200)
output_box.config(state="disabled")

tk.Label(root, text="Output",
         bg=CARD, fg=TEXT,
         font=("Segoe UI", 12, "bold")).place(x=380, y=210)

# -------------------------------
# RUN
# -------------------------------
root.mainloop()