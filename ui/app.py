import sys
from pathlib import Path
from PyQt5.QtWidgets import QApplication
from ui.main_window import MainWindow

def load_qss(app):
    qss_path = (Path(__file__).parent / "assets" /"style.qss").absolute()
    with open(qss_path, "r") as f:
        app.setStyleSheet(f.read())

def main():
    app = QApplication(sys.argv)

    load_qss(app)

    window = MainWindow()
    window.show()

    sys.exit(app.exec_())