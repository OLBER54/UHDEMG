"""Live raw EMG display using the shared acquisition interface."""
from collections import deque
import time
import tkinter as tk
from tkinter import ttk
import numpy as np
from dataAcq import DataAcqPage, HAS_MATPLOTLIB
if HAS_MATPLOTLIB:
    from matplotlib.figure import Figure
    from matplotlib.backends.backend_tkagg import FigureCanvasTkAgg


def port_slice(counts, port):
    """Native columns are packed by port, patch slot, then channel."""
    index = 'ABCDEFGH'.index(port)
    start = sum(counts[:index]) * 32
    return slice(start, start + counts[index] * 32)


def envelope(times, values, bins=400):
    """Retain bin extrema in time order for display only."""
    if len(times) <= bins * 2:
        return times, values
    width = int(np.ceil(len(times) / bins))
    full = len(times) // width * width
    blocks = values[:full].reshape(-1, width)
    offsets = np.arange(len(blocks)) * width
    indices = np.sort(np.column_stack((offsets + blocks.argmin(axis=1),
                                       offsets + blocks.argmax(axis=1))), axis=1).ravel()
    indices = np.concatenate((indices, np.arange(full, len(times))))
    return times[indices], values[indices]


class DemoPage(DataAcqPage):
    def __init__(self, *args, **kwargs):
        self._chunks = deque()
        self._counts = [0] * 8
        self._names = [[] for _ in range(8)]
        self._last_draw = 0.0
        super().__init__(*args, **kwargs)
        self.rowconfigure(0, weight=2)

    def _build_graph(self, parent):
        controls = ttk.Frame(parent)
        controls.pack(fill='x')
        ttk.Label(controls, text='Raw EMG — Port').pack(side='left')
        self.view_port = tk.StringVar()
        self.port_selector = ttk.Combobox(controls, textvariable=self.view_port,
                                        state='disabled', width=3)
        self.port_selector.pack(side='left', padx=6)
        self.port_selector.bind('<<ComboboxSelected>>', self._selection_changed)
        ttk.Label(controls, text='Channel').pack(side='left')
        self.view_channel = tk.StringVar()
        self.channel_selector = ttk.Combobox(controls, textvariable=self.view_channel,
                                            state='disabled', width=4)
        self.channel_selector.pack(side='left', padx=6)
        self.channel_selector.bind('<<ComboboxSelected>>', self._selection_changed)
        ttk.Label(controls, text='Range (± µV)').pack(side='left')
        self.view_range = tk.StringVar(value='500')
        scale = ttk.Combobox(controls, textvariable=self.view_range, state='readonly',
                             values=(100, 250, 500, 1000, 2500, 5000, 10000), width=7)
        scale.pack(side='left', padx=6)
        scale.bind('<<ComboboxSelected>>', self._selection_changed)
        ttk.Label(controls, text='Last 2 seconds').pack(side='left')
        self.graph_status = tk.StringVar(value='Connect, then press Start in Demo to view signals.')
        ttk.Label(parent, textvariable=self.graph_status).pack(anchor='w')
        if not HAS_MATPLOTLIB:
            ttk.Label(parent, text='Install matplotlib to display raw signals.').pack()
            return
        self.figure = Figure(figsize=(10, 3), dpi=100)
        self.figure.subplots_adjust(left=.09, right=.98, bottom=.2, top=.84)
        self.axes = self.figure.add_subplot(111)
        self.canvas = FigureCanvasTkAgg(self.figure, master=parent)
        self.canvas.get_tk_widget().configure(width=300, height=180)
        self.canvas.get_tk_widget().pack(fill='both', expand=True)
        self._configure_axes()

    def _configure_axes(self):
        if not self.canvas:
            return
        self.axes.clear()
        self.axes.set_xlim(0, 2)
        scale = float(self.view_range.get())
        self.axes.set_ylim(-scale, scale)
        self.axes.set_xlabel('Time (s)')
        self.axes.set_ylabel('Amplitude (µV)')
        self.axes.grid(alpha=.25)
        self._line, = self.axes.plot([], [], linewidth=.8, color='#1769aa')
        if self.view_port.get() and self.view_channel.get():
            channel = int(self.view_channel.get())
            slot = (channel - 1) // 32
            names = self._names['ABCDEFGH'.index(self.view_port.get())]
            name = names[slot] if slot < len(names) else f'Patch {slot + 1}'
            self.axes.set_title(
                f'Port {self.view_port.get()} · Channel {channel} · {name} '
                f'(patch channel {(channel - 1) % 32 + 1})', fontsize=10)
        self.canvas.draw_idle()

    def _selection_changed(self, _event=None):
        count = self._counts['ABCDEFGH'.index(self.view_port.get())] * 32 if self.view_port.get() else 0
        channels = [str(i) for i in range(1, count + 1)]
        self.channel_selector.configure(values=channels,
                                        state='readonly' if channels else 'disabled')
        if self.view_channel.get() not in channels:
            self.view_channel.set(channels[0] if channels else '')
        self._configure_axes()
        self._draw_raw()

    def set_connected(self, connected):
        super().set_connected(connected)
        if connected:
            counts = list(self.parameters['port_patches'])
            names = self.parameters['port_patch_names']
            if counts != self._counts or names != self._names:
                self._chunks.clear()
            self._counts = counts
            self._names = [list(items) for items in names]
            ports = [p for p, n in zip('ABCDEFGH', counts) if n]
            self.port_selector.configure(values=ports, state='readonly')
            if self.view_port.get() not in ports:
                self.view_port.set(ports[0] if ports else '')
            if not self._chunks:
                self.graph_status.set('Select a port and channel, then press Start in Demo to view signals.')
        else:
            self._chunks.clear()
            self._counts = [0] * 8
            self.view_port.set('')
            self.port_selector.configure(values=(), state='disabled')
            self.graph_status.set('Connect, then press Start in Demo to view signals.')
        self._selection_changed()

    def _begin_acquisition(self):
        self._chunks.clear()
        self._last_draw = 0.0
        self._configure_axes()
        self.graph_status.set('Waiting for samples…')
        super()._begin_acquisition()

    def on_new_data(self, times, data):
        if not self.canvas or not len(times):
            return
        if data.ndim != 2 or data.shape != (len(times), sum(self._counts) * 32):
            self.graph_status.set('Cannot display: received channels do not match the port configuration.')
            return
        cutoff = times[-1] - 2.0
        first = np.searchsorted(times, cutoff)
        self._chunks.append((times[first:], data[first:]))
        while self._chunks and self._chunks[0][0][-1] < cutoff:
            self._chunks.popleft()
        # Acquisition retains every sample; only redraws are rate-limited.
        if time.monotonic() - self._last_draw >= .15:
            self._draw_raw()

    def _draw_raw(self):
        if not self.canvas or not self._chunks or not self.view_port.get() or not self.view_channel.get():
            return
        column = port_slice(self._counts, self.view_port.get()).start + int(self.view_channel.get()) - 1
        times = np.concatenate([chunk[0] for chunk in self._chunks])
        values = np.concatenate([chunk[1][:, column] for chunk in self._chunks])
        start = np.searchsorted(times, times[-1] - 2.0)
        times, values = times[start:], values[start:]
        scale = float(self.view_range.get())
        x, y = envelope(times, values, bins=max(400, int(self.axes.bbox.width)))
        self._line.set_data(x, y)
        end = max(2.0, float(times[-1]))
        self.axes.set_xlim(end - 2.0, end)
        clipped = ' · Signal exceeds display range' if np.any(np.abs(values) > scale) else ''
        self.graph_status.set(
            f'Port {self.view_port.get()} · Channel {self.view_channel.get()} · '
            f'Raw samples, no added filtering{clipped}')
        self._last_draw = time.monotonic()
        self.canvas.draw_idle()

    def _finish_acquisition(self):
        super()._finish_acquisition()
        self._draw_raw()
