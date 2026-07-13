import re
import tkinter as tk
from tkinter import filedialog, messagebox, scrolledtext, simpledialog
import subprocess
import threading

# === Translation Dictionaries ===

TRANSLATION_MAP = {
    # Types
    "int": "nambari",
    "bool": "booli",

    # Boolean values
    "true": "kweli",
    "false": "uongo",

    # Control
    "if": "kama",
    "else": "vinginevyo",
    "while": "wakati",
    "return": "rudisha",

    # Logic
    "and": "na",
    "or": "au",
    "not": "si",

    # IO
    "print": "chapisha",

    # Main
    "main": "kazi_kuu",

    # Assignment
    "=": "kabidhi",
    
    # Comparisons
    ">=": "zaidi_sawa",
    "<=": "ndogo_sawa",
    "==": "sawa",
    "!=": "si_sawa",
    ">": "zaidi",
    "<": "ndogo_kuliko"
}

REVERSE_TRANSLATION_MAP = {v: k for k, v in TRANSLATION_MAP.items()}

COMPILER_PATH = "compiler.exe"

class MiniCompilerGUI:
    def __init__(self, root):
        self.root = root
        self.root.title("MiniCompiler GUI v1.0")
        self.root.geometry("950x650")

        # === Menu ===
        self.menu = tk.Menu(root)
        root.config(menu=self.menu)
        file_menu = tk.Menu(self.menu, tearoff=0)
        file_menu.add_command(label="New", command=self.new_file)
        file_menu.add_command(label="Open", command=self.open_file)
        file_menu.add_command(label="Save", command=self.save_file)
        file_menu.add_separator()
        file_menu.add_command(label="Exit", command=root.quit)
        self.menu.add_cascade(label="File", menu=file_menu)

        help_menu = tk.Menu(self.menu, tearoff=0)
        help_menu.add_command(label="About", command=self.show_help)
        self.menu.add_cascade(label="Help", menu=help_menu)

        # === Top buttons ===
        button_frame = tk.Frame(root, bd=2, relief=tk.RAISED)
        button_frame.pack(fill=tk.X, padx=5, pady=5)

        tk.Button(button_frame,
          text="Compile",
          command=self.run_compile_thread
          ).pack(side=tk.LEFT, padx=5)

        tk.Button(button_frame,
                  text="Calculator",
                  command=self.toggle_calculator
                  ).pack(side=tk.LEFT, padx=5)

        tk.Button(button_frame,
                  text="Tafsiri",
                  command=lambda: self.translate_code("EN_TO_SW")
                  ).pack(side=tk.LEFT, padx=5)

        tk.Button(button_frame,
                  text="Translate",
                  command=lambda: self.translate_code("SW_TO_EN")
                  ).pack(side=tk.LEFT, padx=5)
        # === Main PanedWindow (Editor top, bottom panels) ===
        main_pane = tk.PanedWindow(root, orient=tk.VERTICAL, sashrelief=tk.RAISED)
        main_pane.pack(fill=tk.BOTH, expand=True)

        editor_frame = tk.Frame(main_pane)

        # Line numbers widget
        self.line_numbers = tk.Text(editor_frame,
                                    width=4,
                                    padx=3,
                                    takefocus=0,
                                    border=0,
                                    background='lightgrey',
                                    state='disabled',
                                    font=("Consolas", 12))

        self.line_numbers.pack(side=tk.LEFT, fill=tk.Y)

        # Main editor
        self.editor = tk.Text(editor_frame,
                              font=("Consolas", 12),
                              undo=True)

        self.editor.pack(side=tk.RIGHT, fill=tk.BOTH, expand=True)
        self.editor.bind("<MouseWheel>", self.sync_mouse_scroll)

        # Scrollbar
        self.scrollbar = tk.Scrollbar(editor_frame)
        self.scrollbar.pack(side=tk.RIGHT, fill=tk.Y)

        self.editor.config(yscrollcommand=self.on_editor_scroll)
        self.scrollbar.config(command=self.on_scrollbar_scroll)

        main_pane.add(editor_frame)
        # === Syntax Highlighting Setup ===
        self.keywords = ["if", "kama", "else", "vinginevyo"]
        self.types = ["int", "nambari", "bool", "booli"]
        self.booleans = ["true", "kweli", "false", "uongo"]
        self.loops = ["while", "wakati"]
        self.functions = ["main", "kazi_kuu"]

        # Tag colors
        self.editor.tag_config("keyword", foreground="blue")
        self.editor.tag_config("type", foreground="purple")
        self.editor.tag_config("boolean", foreground="orange")
        self.editor.tag_config("loop", foreground="darkgreen")
        self.editor.tag_config("function", foreground="brown")

        # Bind highlighting to typing
        self.editor.bind("<KeyRelease>", self.on_key_release)
        self.editor.bind("<MouseWheel>", self.update_line_numbers)

        # Bind Ctrl+Enter to compile (Enter alone will insert newline)
        self.editor.bind("<Control-Return>", lambda e: self.run_compile_thread())

        # Bottom pane (Output/Errors + Calculator)
        bottom_pane = tk.PanedWindow(main_pane, orient=tk.HORIZONTAL, sashrelief=tk.RAISED)
        main_pane.add(bottom_pane)

        # Left side: Output/Errors
        left_pane = tk.PanedWindow(bottom_pane, orient=tk.VERTICAL, sashrelief=tk.RAISED)
        bottom_pane.add(left_pane)

        # Output
        output_frame = tk.Frame(left_pane)
        tk.Label(output_frame, text="Output:").pack(anchor="w")
        self.output_area = scrolledtext.ScrolledText(output_frame, font=("Consolas", 11))
        self.output_area.pack(fill=tk.BOTH, expand=True)
        left_pane.add(output_frame)

        # Errors
        error_frame = tk.Frame(left_pane)
        tk.Label(error_frame, text="Errors:").pack(anchor="w")
        self.error_area = scrolledtext.ScrolledText(error_frame, font=("Consolas", 11), fg="red")
        self.error_area.pack(fill=tk.BOTH, expand=True)
        left_pane.add(error_frame)

        # Right side: Calculator
        calc_panel = tk.Frame(bottom_pane, bd=2, relief=tk.GROOVE)
        bottom_pane.add(calc_panel)
        tk.Label(calc_panel, text="Kikokotoo (Calculator)", font=("Arial", 12, "bold")).pack(pady=5)

        self.calc_entry = tk.Entry(calc_panel, width=25, font=("Consolas", 12))
        self.calc_entry.pack(pady=5)
        tk.Button(calc_panel, text="Hesabu", command=self.calculate_expression).pack(pady=3)
        tk.Button(calc_panel, text="Futa Historia", command=self.clear_history).pack(pady=3)
        tk.Label(calc_panel, text="Historia:", font=("Arial", 10)).pack()
        self.history_list = tk.Listbox(calc_panel)
        self.history_list.pack(fill=tk.BOTH, expand=True, pady=5)

        self.history = []
        self.update_line_numbers()
    def highlight_syntax(self, event=None):
        content = self.editor.get("1.0", "end-1c")

        # Remove previous tags
        for tag in ["keyword", "type", "boolean", "loop", "function"]:
            self.editor.tag_remove(tag, "1.0", "end")

        def apply_highlight(words, tag):
            for word in words:
                for match in re.finditer(r'\b' + re.escape(word) + r'\b', content):
                    start = f"1.0+{match.start()}c"
                    end = f"1.0+{match.end()}c"
                    self.editor.tag_add(tag, start, end)

        apply_highlight(self.keywords, "keyword")
        apply_highlight(self.types, "type")
        apply_highlight(self.booleans, "boolean")
        apply_highlight(self.loops, "loop")
        apply_highlight(self.functions, "function")
    # === Menu functions ===
    def new_file(self):
        self.editor.delete(1.0, tk.END)
    def on_key_release(self, event=None):
        self.highlight_syntax()
        self.update_line_numbers()
    def update_line_numbers(self, event=None):
        self.line_numbers.config(state='normal')
        self.line_numbers.delete("1.0", tk.END)

        line_count = int(self.editor.index('end-1c').split('.')[0])

        line_numbers_string = "\n".join(str(i) for i in range(1, line_count + 1))

        self.line_numbers.insert("1.0", line_numbers_string)
        self.line_numbers.config(state='disabled')
    def on_editor_scroll(self, *args):
        self.scrollbar.set(*args)
        self.line_numbers.yview_moveto(args[0])

    def on_scrollbar_scroll(self, *args):
        self.editor.yview(*args)
        self.line_numbers.yview(*args)
    def sync_mouse_scroll(self, event):
        self.line_numbers.yview_moveto(self.editor.yview()[0])

    def open_file(self):
        path = filedialog.askopenfilename(filetypes=[("C Files", "*.c"), ("All Files", "*.*")])
        if path:
            with open(path, "r") as f:
                self.editor.delete(1.0, tk.END)
                self.editor.insert(tk.END, f.read())

    def save_file(self):
        path = filedialog.asksaveasfilename(defaultextension=".c", filetypes=[("C Files", "*.c")])
        if path:
            with open(path, "w") as f:
                f.write(self.editor.get(1.0, tk.END))
            messagebox.showinfo("Saved", f"Program saved to {path}")

    def show_help(self):
        messagebox.showinfo("MiniCompiler Help",
                            "Use the editor to write code.\nClick 'Compile Program' to compile.\n"
                            "Use Ctrl+Enter to compile quickly.\n"
                            "Output and errors show in the bottom sections.")

    # === Thread wrappers ===
    def run_compile_thread(self):
        code = self.editor.get(1.0, tk.END)
        if not code.strip():
            messagebox.showwarning("Warning", "No code to compile!")
            return
        threading.Thread(target=self.compile_program, args=(code,), daemon=True).start()

    def toggle_calculator(self):
        messagebox.showinfo("Calculator", "Calculator is available on the right panel.")

    # === Compile program ===
    def compile_program(self, code):
        try:
            proc = subprocess.Popen([COMPILER_PATH],
                                    stdin=subprocess.PIPE,
                                    stdout=subprocess.PIPE,
                                    stderr=subprocess.PIPE,
                                    text=True,
                                    encoding='utf-8')
            proc.stdin.write(code.rstrip() + "\n")
            proc.stdin.close()

            out, err = proc.communicate(timeout=10)

            self.root.after(0, lambda: [
                self.output_area.delete(1.0, tk.END),
                self.output_area.insert(tk.END, out),
                self.error_area.delete(1.0, tk.END),
                self.error_area.insert(tk.END, err),
                messagebox.showinfo("Done", "Compilation finished!")
            ])

        except subprocess.TimeoutExpired:
            proc.kill()
            self.root.after(0, lambda: self.output_area.insert(tk.END, "\n[Timeout] Compiler did not exit."))
        except Exception as ex:
            self.root.after(0, lambda: messagebox.showerror("Error", str(ex)))

    # === Calculator Functions ===
    def calculate_expression(self):
        expr = self.calc_entry.get().strip()
        if not expr:
            return

        threading.Thread(target=self.run_calc_backend, args=(expr,), daemon=True).start()

    def run_calc_backend(self, expr):
        try:
            proc = subprocess.Popen([COMPILER_PATH],
                                    stdin=subprocess.PIPE,
                                    stdout=subprocess.PIPE,
                                    stderr=subprocess.PIPE,
                                    text=True,
                                    encoding='utf-8')

            program = f"nambari kazi_kuu() {{ chapisha({expr}); }}\n"

            proc.stdin.write(program)
            proc.stdin.close()

            out, err = proc.communicate(timeout=8)
            self.root.after(0, lambda: self.update_calc_ui(expr, out, err))

        except Exception as ex:
            self.root.after(0, lambda: messagebox.showerror("Error", str(ex)))

    def update_calc_ui(self, expr, out, err):
        if err.strip():
            self.error_area.delete(1.0, tk.END)
            self.error_area.insert(tk.END, err)
            return

        self.output_area.delete(1.0, tk.END)
        self.output_area.insert(tk.END, out)

        result_line = out.strip().split("\n")[-1]
        record = f"{expr} ni {result_line}"
        self.history.append(record)
        self.history_list.insert(tk.END, record)

        self.calc_entry.delete(0, tk.END)

    def clear_history(self):
        self.history.clear()
        self.history_list.delete(0, tk.END)
    # === Translation Function ===
    def translate_code(self, direction="EN_TO_SW"):
        content = self.editor.get("1.0", "end-1c")

        if direction == "EN_TO_SW":
            mapping = TRANSLATION_MAP
        else:
            mapping = REVERSE_TRANSLATION_MAP

        # Replace longer tokens first
        for word in sorted(mapping.keys(), key=len, reverse=True):
            replacement = mapping[word]

            # Operators handled directly
            if word in [">=", "<=", "==", "!=", ">", "<", "="]:
                content = content.replace(word, replacement)
            else:
                content = re.sub(r'\b' + re.escape(word) + r'\b',
                                 replacement,
                                 content)

        self.editor.delete("1.0", tk.END)
        self.editor.insert(tk.END, content)

if __name__ == "__main__":
    root = tk.Tk()
    app = MiniCompilerGUI(root)
    root.mainloop()