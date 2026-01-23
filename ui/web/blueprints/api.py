import os
import datetime as dt

from flask import Blueprint, abort, request, render_template, send_file, Response
from core.Polyfiler import polyfiler
from settings import settings

router = Blueprint("logic", __name__)

allowed_filetypes = ["image", "video", "html"]
accept_match = {
    "image": "image/*",
    "video": "video/*",
    "html": ".html"
}

@router.route("/add/<filetype>", methods=["POST"])
def add_file(filetype: str):
    if filetype not in allowed_filetypes:
        abort(400, "Bad filetype")
    file = request.files["file"]
    file.save(os.path.join(settings.INPUT_DIR, f"input_{filetype}"))
    polyfiler.configure_file(filetype, "set")
    return {"status": "success", "details": f"{filetype.capitalize()} file was set successfully"}
    
@router.route("/remove/<filetype>", methods=["POST"])
def remove_file(filetype: str):
    if filetype not in allowed_filetypes:
        abort(400, "Bad filetype")
    polyfiler.configure_file(filetype, "unset")
    return {"status": "success", "details": f"{filetype.capitalize()} file was unset successfully"}


@router.route("/")
def index():
    return render_template(
        "index.html",
        filetypes=allowed_filetypes,
        accept=accept_match,
        year=dt.datetime.today().year,
        version=settings.VERSION
    )

@router.route("/merge")
def merge():
    file = polyfiler.merge(full=True)
    return send_file(file, as_attachment=True)

@router.route("/cleanup")
def cleanup():
    polyfiler.cleanup()
    polyfiler.clean_output()
    return Response(status=200)