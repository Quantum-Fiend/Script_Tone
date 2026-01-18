import tkinter as tk
from matplotlib.backends.backend_tkagg import FigureCanvasTkAgg
from matplotlib.figure import Figure
import numpy as np
import threading
import time
from polydsp import Graph

# Configuration
SAMPLE_RATE = 44100
BLOCK_SIZE = 512
MAX_Y = 1.0

class VisualizerApp:
    def __init__(self, root):
        self.root = root
        self.root.title("SonicForge Real-Time Visualizer")
        
        # UI Setup
        self.fig = Figure(figsize=(8, 4), dpi=100)
        self.ax = self.fig.add_subplot(111)
        self.ax.set_ylim(-MAX_Y, MAX_Y)
        self.ax.set_xlim(0, BLOCK_SIZE)
        self.line, = self.ax.plot(np.zeros(BLOCK_SIZE))
        
        self.canvas = FigureCanvasTkAgg(self.fig, master=root)
        self.canvas.get_tk_widget().pack(side=tk.TOP, fill=tk.BOTH, expand=1)
        
        # Audio Engine Setup
        self.graph = Graph(SAMPLE_RATE, 64)
        
        print("Setting up DSP Graph...")
        self.osc = self.graph.add_oscillator(220.0) # A3
        self.filter = self.graph.add_filter(0, 1000.0, 2.0) # LPF Resonant
        
        # Osc -> Filter
        self.graph.connect(self.osc, 0, self.filter, 0)
        
        # Controls
        ctrl_frame = tk.Frame(root)
        ctrl_frame.pack(side=tk.BOTTOM, fill=tk.X)
        
        tk.Label(ctrl_frame, text="Freq (Hz):").pack(side=tk.LEFT)
        self.freq_slider = tk.Scale(ctrl_frame, from_=50, to=1000, orient=tk.HORIZONTAL, command=self.update_freq)
        self.freq_slider.set(220)
        self.freq_slider.pack(side=tk.LEFT, fill=tk.X, expand=1)

        tk.Label(ctrl_frame, text="Cutoff (Hz):").pack(side=tk.LEFT)
        self.cut_slider = tk.Scale(ctrl_frame, from_=100, to=5000, orient=tk.HORIZONTAL, command=self.update_cutoff)
        self.cut_slider.set(1000)
        self.cut_slider.pack(side=tk.LEFT, fill=tk.X, expand=1)
        
        self.running = True
        self.audio_data = np.zeros(BLOCK_SIZE)
        
        # Thread for Audio Processing (Simulated realtime)
        self.thread = threading.Thread(target=self.audio_loop)
        self.thread.start()
        
        # Animation
        self.animate()

    def update_freq(self, val):
        self.osc.set_freq(float(val))

    def update_cutoff(self, val):
        self.filter.set_params(0, float(val), 2.0)

    def audio_loop(self):
        while self.running:
            self.graph.process(BLOCK_SIZE)
            # Capture output from Filter (Node handle inside self.filter)
            # Python binding returns list, convert to numpy
            data = self.filter.get_output(BLOCK_SIZE, 0)
            self.audio_data = np.array(data)
            
            # Sleep to simulate real-time (approx)
            time.sleep(BLOCK_SIZE / SAMPLE_RATE)

    def animate(self):
        if not self.running: return
        self.line.set_ydata(self.audio_data)
        self.canvas.draw()
        self.root.after(50, self.animate)

    def close(self):
        self.running = False
        self.thread.join()
        self.graph.destroy()
        self.root.quit()

if __name__ == "__main__":
    root = tk.Tk()
    app = VisualizerApp(root)
    root.protocol("WM_DELETE_WINDOW", app.close)
    root.mainloop()
