from PyQt5 import QtWidgets, QtCore


class FileBlock(QtWidgets.QFrame):

    fileSelected = QtCore.pyqtSignal(str, str)
    fileRemoved = QtCore.pyqtSignal(str)

    def __init__(self, filetype):
        super().__init__()

        self.filetype = filetype
        self.has_file = False

        self.setObjectName("file-block")

        layout = QtWidgets.QVBoxLayout(self)

        title = QtWidgets.QLabel(filetype.capitalize())
        title.setObjectName("file-title")

        layout.addWidget(title)

        self.button = QtWidgets.QPushButton("Select file")
        self.button.clicked.connect(self.select_file)

        layout.addWidget(self.button)

        remove_btn = QtWidgets.QPushButton("Remove")
        remove_btn.setObjectName("danger")
        remove_btn.clicked.connect(self.remove_file)

        layout.addWidget(remove_btn)

        self.status = QtWidgets.QLabel("Not set")
        self.status.setObjectName("file-status")

        layout.addWidget(self.status)

    def select_file(self):

        path, _ = QtWidgets.QFileDialog.getOpenFileName(self)

        if not path:
            return

        self.has_file = True

        name = path.split("/")[-1]

        self.status.setText(f"Selected: {name}")

        self.fileSelected.emit(self.filetype, path)

    def remove_file(self):

        if not self.has_file:
            return

        self.reset()

        self.fileRemoved.emit(self.filetype)

    def reset(self):

        self.has_file = False
        self.status.setText("Not set")