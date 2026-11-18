from PyQt5 import QtWidgets, QtCore


class LoaderOverlay(QtWidgets.QWidget):

    def __init__(self, parent=None):
        super().__init__(parent)

        self.setObjectName("loader-overlay")

        layout = QtWidgets.QVBoxLayout(self)

        layout.setAlignment(QtCore.Qt.AlignCenter)

        card = QtWidgets.QFrame()
        card.setObjectName("loader-card")

        card_layout = QtWidgets.QVBoxLayout(card)

        title = QtWidgets.QLabel("Merging your files...")
        title.setObjectName("loader-title")

        text = QtWidgets.QLabel("Processing components")
        text.setObjectName("loader-text")

        bar = QtWidgets.QProgressBar()
        bar.setRange(0, 0)

        card_layout.addWidget(title)
        card_layout.addWidget(bar)
        card_layout.addWidget(text)

        layout.addWidget(card)

        self.hide()

    def show(self):
        super().show()
        self.raise_()

    def hide(self):
        super().hide()