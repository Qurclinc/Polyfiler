import os
import sys

class Settings:
    VERSION: str = "v1.0.2"
    
    BASE_DIR: str = os.path.abspath("./files")
    TMP_PATH: str = os.path.abspath(os.path.join(BASE_DIR, "tmp"))
    INPUT_DIR: str = os.path.abspath(os.path.join(BASE_DIR, "input"))
    OUTPUT_DIR: str = os.path.abspath(os.path.join(BASE_DIR, "output"))
    
    MP4EDIT: str = os.path.abspath(os.path.join(
        "./core", "bin", "mp4edit" + (".exe" if sys.platform == "win32" else "")
    ))
    
    HOST: str = "0.0.0.0"
    PORT: int = 40143
    MAX_CONTENT_LENGTH = 8 * 1024 * 1024 * 1024 # 8 GB for flask
    
settings = Settings()