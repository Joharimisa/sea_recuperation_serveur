#!/usr/bin/env python3

import tkinter as tk
import subprocess
import os
import re
from datetime import datetime

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
AUDIT_SCRIPT = os.path.join(SCRIPT_DIR, "..", "bash", "SEA.sh")

# design
BG = "#0a0a0a"
CARD = "#141414"
BORDER = "#2a2a2a"
WHITE = "#e8e8e8"
GREY = "#808080"
GOLD = "#c0a060"
BAR = "#111111"

SECTIONS = [
    "PRELEVEMENT D'INFORMATION",
    "SYSTEME D'EXPLOITATION ET NOYAU",
    "MATERIEL (CPU, RAM, DISQUES)",
    "RESEAU",
    "CHARGE SYSTEME & TOP PROCESSUS",
    "LOGICIELS ET PAQUETS",
    "SECURITE ET UTILISATEURS",
]

SUBTITLES = ["Memoire", "Stockage", "Toutes les Partitions", "Top 3", "Sessions Actives"]

class App:
    def __init__(self, root):
        self.root = root
        self.root.title("SEA")
        self.root.configure(bg=BG)
        self.root.geometry("960x720")
        self.root.minsize(780, 500)

        self._build_header()
        self._build_body()
        self._build_footer()
        self.refresh()

    def _build_header(self):
        bar = tk.Frame(self.root, bg=BAR, height=50)
        bar.pack(fill=tk.X)
        bar.pack_propagate(False)

        tk.Label(bar, text="SEA", font=("Helvetica", 15, "bold"), fg=WHITE, bg=BAR).pack(side=tk.LEFT, padx=(20, 4), pady=10)

        self.btn = tk.Button(
            bar, text="ACTUALISER", font=("Helvetica", 9, "bold"),
            fg=BG, bg=WHITE, activebackground=GREY, relief=tk.FLAT,
            padx=14, pady=3, cursor="hand2", command=self.refresh
        )
        self.btn.pack(side=tk.RIGHT, padx=20, pady=10)
        tk.Frame(self.root, bg=BORDER, height=1).pack(fill=tk.X)

    def _build_body(self):
        wrap = tk.Frame(self.root, bg=BG)
        wrap.pack(fill=tk.BOTH, expand=True)

        self.canvas = tk.Canvas(wrap, bg=BG, highlightthickness=0)
        sb = tk.Scrollbar(wrap, orient=tk.VERTICAL, command=self.canvas.yview, width=6)
        self.canvas.configure(yscrollcommand=sb.set)
        sb.pack(side=tk.RIGHT, fill=tk.Y)
        self.canvas.pack(side=tk.LEFT, fill=tk.BOTH, expand=True)

        self.content = tk.Frame(self.canvas, bg=BG)
        self.cw = self.canvas.create_window((0, 0), window=self.content, anchor="nw")
        self.content.bind("<Configure>", lambda e: self.canvas.configure(scrollregion=self.canvas.bbox("all")))
        self.canvas.bind("<Configure>", lambda e: self.canvas.itemconfig(self.cw, width=e.width))

    def _build_footer(self):
        tk.Frame(self.root, bg=BORDER, height=1).pack(fill=tk.X, side=tk.BOTTOM)
        foot = tk.Frame(self.root, bg=BAR, height=26)
        foot.pack(fill=tk.X, side=tk.BOTTOM)
        foot.pack_propagate(False)
        self.status = tk.Label(foot, text="", font=("Consolas", 8), fg=GREY, bg=BAR)
        self.status.pack(side=tk.LEFT, padx=20)

    def _clean_text(self, text):
        text = text.upper()
        text = text.replace("É", "E").replace("È", "E").replace("Ê", "E").replace("Ë", "E")
        text = text.replace("À", "A").replace("Â", "A")
        text = text.replace("Ù", "U").replace("Û", "U")
        text = text.replace("Ô", "O")
        text = text.replace("Î", "I").replace("Ï", "I")
        text = text.replace("Ç", "C")
        return text

    def refresh(self):
        self.btn.config(state=tk.DISABLED, text="CHARGEMENT...")
        self.status.config(text="Execution du script...")
        self.root.update_idletasks()

        try:
            # on lance le script bash et on recupere la sortie directement en memoire
            r = subprocess.run(["bash", AUDIT_SCRIPT], capture_output=True, text=True, timeout=30)
            raw = r.stdout
        except Exception as e:
            raw = f"[ERREUR] {e}"

        # on supprime les codes couleurs ansi
        clean = re.sub(r'\x1b\[[0-9;]*m', '', raw)

        sections = []
        title = None
        lines = []

        for line in clean.splitlines():
            s = line.strip()
            if not s or s.startswith("====="):
                continue
            if "RECUPERATION D'INFORMATION SUR" in self._clean_text(s):
                continue
            if s.startswith("Script de capture"):
                continue

            matched = None
            ns = self._clean_text(s)
            for t in SECTIONS:
                if t == ns:
                    matched = t
                    break

            if matched:
                if title:
                    sections.append((title, lines))
                title = matched
                lines = []
            elif title:
                lines.append(s)

        if title:
            sections.append((title, lines))

        # nettoyage de l'affichage precedent
        for w in self.content.winfo_children():
            w.destroy()

        tk.Frame(self.content, bg=BG, height=10).pack()
        for t, l in sections:
            self._card(t, l)
        tk.Frame(self.content, bg=BG, height=16).pack()

        self.status.config(text=f"Actualise a {datetime.now().strftime('%H:%M:%S')}")
        self.btn.config(state=tk.NORMAL, text="ACTUALISER")
        self.canvas.yview_moveto(0)

    def _card(self, title, lines):
        card = tk.Frame(self.content, bg=CARD, highlightbackground=BORDER, highlightthickness=1)
        card.pack(fill=tk.X, padx=14, pady=3)

        tk.Label(card, text=title, font=("Consolas", 10, "bold"), fg=GOLD, bg=CARD, anchor="w").pack(fill=tk.X, padx=14, pady=(10, 4))
        tk.Frame(card, bg=BORDER, height=1).pack(fill=tk.X, padx=14)

        body = tk.Frame(card, bg=CARD)
        body.pack(fill=tk.X, padx=14, pady=(6, 12))

        for line in lines:
            if not line.strip():
                continue
            
            is_sub = False
            for p in SUBTITLES:
                if p in line:
                    is_sub = True
                    break

            if is_sub:
                tk.Label(body, text=line, font=("Consolas", 9, "bold"), fg=GREY, bg=CARD, anchor="w").pack(fill=tk.X, pady=(4, 0))
            elif ":" in line and not line.startswith("PID") and not line.startswith("Filesystem"):
                k, v = line.split(":", 1)
                row = tk.Frame(body, bg=CARD)
                row.pack(fill=tk.X, pady=1)
                tk.Label(row, text=k.strip(), font=("Consolas", 9), fg=GREY, bg=CARD, anchor="w", width=30).pack(side=tk.LEFT)
                tk.Label(row, text=v.strip(), font=("Consolas", 9), fg=WHITE, bg=CARD, anchor="w").pack(side=tk.LEFT, padx=(4, 0))
            else:
                tk.Label(body, text=line, font=("Consolas", 9), fg=GREY, bg=CARD, anchor="w").pack(fill=tk.X)


if __name__ == "__main__":
    root = tk.Tk()
    app = App(root)
    root.mainloop()
