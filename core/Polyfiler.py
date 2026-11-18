import subprocess
import os
import json
from PIL import Image
from pathlib import Path
from settings import settings
from typing import Literal


class Polyfiler:
    def __init__(self):
        
        self.extra = ""
        self.__init_tmps()
        
        self.input_video = os.path.join(settings.INPUT_DIR, "empty.mp4")
        self.input_image = os.path.join(settings.INPUT_DIR, "empty.png")
        
        self.filetypes = {
            "image": {"attr": "input_image", "set": "input_image", "unset": "empty.png"},
            "video": {"attr": "input_video", "set": "input_video", "unset": "empty.mp4"},
            "html": {"attr": "html_file", "set": "input_html", "unset": "empty.html"},
        }
        
        
    def __init_tmps(self):
        # self.tmp = os.urandom(10).hex()
        self.tmp = "e0558d31c53b944457d6"
        self.output_file = Path(os.path.join(settings.OUTPUT_DIR, f"polyfile{int(os.urandom(4).hex(), 16)}"))
        
        self.png_file: Path = Path(os.path.join(settings.TMP_PATH, self.tmp + ".png"))
        self.atom_file: Path = Path(os.path.join(settings.TMP_PATH, self.tmp + ".atom"))
        # self.html_file: Path = Path(os.path.join(settings.INPUT_DIR, "input_html"))
        self.html_file: Path = Path(os.path.join(settings.INPUT_DIR, "empty.html"))
        self.pdf_file: Path = None
        
        self.ftyp_buffer = bytearray(256 + 32)
        
        self.one_mp4_file = Path(os.path.join(settings.TMP_PATH, self.tmp + "1.mp4"))
        self.two_mp4_file = Path(os.path.join(settings.TMP_PATH, self.tmp + "2.mp4"))
        
    def configure_file(
        self,
        filetype: Literal["image", "video", "html"],
        action: Literal["set", "unset"]
    ):
        try:
            data = self.filetypes[filetype]
            attr_name = data["attr"]
            value = os.path.join(settings.INPUT_DIR, data[action])
            if action == "unset":
                try:
                    os.remove(os.path.join(settings.INPUT_DIR, data["set"]))
                except FileNotFoundError:
                    pass
            setattr(self, attr_name, value)
        except KeyError:
            raise TypeError
        
    def __prepare_ftyp_buffer(self):
        self.ftyp_buffer[2] = 1
        self.ftyp_buffer[4:8] = b"ftyp"
        
        self.ftyp_buffer[3] = 32
        self.ftyp_buffer[256:256+32] = bytes([
            0x00, 0x00, 0x00, 0x20, 0x66, 0x74, 0x79, 0x70,
            0x69, 0x73, 0x6f, 0x6d, 0x00, 0x00, 0x02, 0x00,
            0x69, 0x73, 0x6f, 0x6d, 0x69, 0x73, 0x6f, 0x32,
            0x61, 0x76, 0x63, 0x31, 0x6d, 0x70, 0x34, 0x31,
        ])
        
        self.ftyp_buffer[12] = 32
        self.ftyp_buffer[14:18] = self.png_file.stat().st_size.to_bytes(4, "little")
        
    def __finish_ftyp(self, offset: int):
        atom_free_addr = 22
        
        self.ftyp_buffer[18:22] = offset.to_bytes(4, "little")
        self.ftyp_buffer[4:8] = bytes([1, 0, 0, 0])
        self.ftyp_buffer[240:256] = b"isomiso2avc1mp41"
        
        self.ftyp_buffer[atom_free_addr:atom_free_addr + len(self.extra)] = self.extra.encode()
        atom_free_addr += len(self.extra)
        
        self.ftyp_buffer[atom_free_addr:atom_free_addr + 4] = b"<!--"
        atom_free_addr += 4
        
    def __normalize_image(self):
        img = Image.open(self.input_image)
        img = img.convert("RGBA")
        
        img.save(
            self.png_file,
            format="PNG",
            optimize=False,
            compress_level=9,
        )
        
    def __evaluate_skip(self, html_string: str):
        skip_buffer_data = bytearray(self.png_file.stat().st_size + len(html_string))
        if self.html_file:
            skip_buffer_data[:len(html_string)] = html_string.encode()
        skip_buffer_data[len(html_string):] = self.png_file.read_bytes()
            
        skip_buffer_head = bytearray(8)
        skip_buffer_head[0:4] = (len(skip_buffer_data) + 8).to_bytes(4, "big")
        skip_buffer_head[4:] = b"skip"
        
        skip_buffer = bytearray(len(skip_buffer_data) + 8)
        skip_buffer[0:8] = skip_buffer_head
        skip_buffer[8:] = skip_buffer_data
        
        return {
            "skipHead": skip_buffer_head,
            "skipData": skip_buffer_data,
            "skipBuffer": skip_buffer
        }
        
    def __operate_atom(
        self, operation: str, param: str, first_file: str, second_file: str, buffer: bytes
    ):
        self.atom_file.write_bytes(buffer)
        res = subprocess.run([
            f"{settings.MP4EDIT}", f"--{operation}", f"{param}:{self.atom_file}", f"{first_file}",
            f"{second_file}"
        ], capture_output=True)
        if res.stderr:
            print(res.stderr)
        
    def __define_offset(self, skip_buffer_head: bytes, html_string: str):
        offset_reference = self.two_mp4_file.read_bytes()
        offset = offset_reference.find(skip_buffer_head) + 8 + len(html_string)
        return offset
        
    def merge(self, full=False):
        
        self.__init_tmps()
        
        self.__normalize_image()
        self.__prepare_ftyp_buffer()
        
        self.__operate_atom("replace", "ftyp", self.input_video, self.one_mp4_file, self.ftyp_buffer)

        html_string = "--><style>body{font-size:0}</style><div style=font-size:initial>" + self.html_file.read_text() + "</div><!--""" if self.html_file else ""
        skip = self.__evaluate_skip(html_string)
        
        self.__operate_atom("insert", "skip", self.one_mp4_file, self.two_mp4_file, skip.get("skipBuffer"))
        
        png_offset = self.__define_offset(skip.get("skipHead"), html_string)
        print(png_offset)
        self.__finish_ftyp(png_offset)
        
        self.__operate_atom("replace", "ftyp", self.two_mp4_file, self.output_file, self.ftyp_buffer)
        with open(self.output_file, "r+b") as f:
            f.seek(3)
            f.write(b"\x00")
        self.cleanup(full)
        return self.output_file
        
    def cleanup(self, full=False):
        return
        directory = settings.BASE_DIR if full else settings.TMP_PATH  
        for root, dirs, files in os.walk(directory):
            for file in files:
                if file != "README.md" and not file.startswith("empty") and not "output" in root:
                    os.remove(os.path.join(root, file))
        for filetype in self.filetypes.keys():
            self.configure_file(filetype, "unset")
                    
    def clean_output(self):
        return
        for root, dirs, files in os.walk(settings.OUTPUT_DIR):
            for file in files:
                if file != "README.md":
                    os.remove(os.path.join(root, file))
                
    def __del__(self):
        self.cleanup(full=True)
        self.clean_output()
                
polyfiler = Polyfiler()