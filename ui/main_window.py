from PyQt5 import QtWidgets, QtCore, QtGui

from .widgets.file_block import FileBlock
from .widgets.loader import LoaderOverlay
from .workers.merge_worker import MergeWorker

from pathlib import Path

FILE_TYPES = ["image", "video", "html", "pdf", "zip"]


class MainWindow(QtWidgets.QMainWindow):

    def __init__(self):
        super().__init__()

        self.setWindowTitle("Polyfiler")
        self.resize(900, 600)
        self.files = {}

        central = QtWidgets.QWidget()
        self.setCentralWidget(central)

        layout = QtWidgets.QVBoxLayout(central)

        # header container
        header_container = QtWidgets.QWidget()
        header_layout = QtWidgets.QHBoxLayout(header_container)

        header_layout.setContentsMargins(0, 0, 0, 0)
        header_layout.setSpacing(10)

        # logo
        self.logo = QtWidgets.QLabel()

        logo_path = Path(__file__).parent / "assets" / "logo.png"

        pixmap = QtGui.QPixmap(str(logo_path))

        if not pixmap.isNull():
            self.logo.setPixmap(
                pixmap.scaled(
                    96,
                    96,
                    QtCore.Qt.KeepAspectRatio,
                    QtCore.Qt.SmoothTransformation
                )
            )

        # title
        header = QtWidgets.QLabel("Polyfiler")
        header.setObjectName("title")

        header_layout.addWidget(self.logo)
        header_layout.addWidget(header)
        header_layout.addStretch()

        layout.addWidget(header_container)

        # card
        self.card = QtWidgets.QFrame()
        self.card.setObjectName("card")

        card_layout = QtWidgets.QVBoxLayout(self.card)

        title = QtWidgets.QLabel("Upload files")
        card_layout.addWidget(title)

        # grid
        self.grid = QtWidgets.QGridLayout()
        card_layout.addLayout(self.grid)

        self.blocks = {}

        for i, filetype in enumerate(FILE_TYPES):

            block = FileBlock(filetype)

            block.fileSelected.connect(self.on_file_selected)
            block.fileRemoved.connect(self.on_file_removed)

            row = i // 3
            col = i % 3

            self.grid.addWidget(block, row, col)

            self.blocks[filetype] = block

        # merge button
        self.merge_btn = QtWidgets.QPushButton("Generate polyfile")
        self.merge_btn.setEnabled(False)
        self.merge_btn.clicked.connect(self.merge)

        card_layout.addWidget(self.merge_btn, alignment=QtCore.Qt.AlignRight)

        layout.addWidget(self.card)

        # loader
        self.loader = LoaderOverlay(self)

        self.worker = None

    def check_merge_button(self):
        count = 0
        for block in self.blocks.values():
            if block.has_file:
                count += 1

        self.merge_btn.setEnabled(count >= 2)

    def on_file_selected(self, filetype, path):

        self.files[filetype] = path
        self.check_merge_button()

    def on_file_removed(self, filetype):

        self.files.pop(filetype)
        self.check_merge_button()

    def merge(self):

        self.loader.show()

        self.worker = MergeWorker(self.files)

        self.worker.finished.connect(self.merge_finished)

        self.worker.start()

    def merge_finished(self):

        self.loader.hide()

        for block in self.blocks.values():
            block.reset()

        self.check_merge_button()