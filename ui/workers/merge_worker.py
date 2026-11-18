import subprocess
import sys
from typing import Dict
from pathlib import Path
from PyQt5 import QtCore


class MergeWorker(QtCore.QThread):

    finished = QtCore.pyqtSignal()
    
    def __init__(self, files: Dict[str, str]):
        super().__init__()
        self.files = files

    def run(self):
        print(self.files)
        binary_path = Path(__file__).parent.parent.parent / "bin" / ("polyfiler-cli" + (".exe" if sys.platform == "win32" else ""))
        cmd = [str(binary_path)]
        for key, value in self.files.items():
            cmd.extend([f"--{key}"])
            cmd.extend([value])
        print(cmd)
        
        subprocess.run(cmd)

        self.finished.emit()