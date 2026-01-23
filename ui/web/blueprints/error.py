from flask import render_template, Blueprint

router = Blueprint("error", __name__)

@router.app_errorhandler(404)
def page_not_found(e):
    return render_template('error.html',
        code=404,
        title="Page Not Found",
        message="The page you're looking for doesn't exist or has been moved.",
        gradient="linear-gradient(135deg, #7aa2f7, #7dcfff)",
        hue=200
    ), 404

@router.app_errorhandler(500)
def internal_server_error(e):
    return render_template('error.html',
        code=500,
        title="Internal Server Error",
        message="Something went wrong on our end. We're working to fix it!",
        gradient="linear-gradient(135deg, #f7768e, #ff9e64)",
        hue=0
    ), 500

@router.app_errorhandler(400)
def bad_request(e):
    return render_template('error.html',
        code=400,
        title="Bad Request",
        message="The server couldn't understand your request.",
        gradient="linear-gradient(135deg, #e0af68, #ff9e64)",
        hue=40
    ), 400

@router.app_errorhandler(403)
def forbidden(e):
    return render_template('error.html',
        code=403,
        title="Forbidden",
        message="You don't have permission to access this resource.",
        gradient="linear-gradient(135deg, #bb9af7, #f5a9f2)",
        hue=280
    ), 403

@router.app_errorhandler(413)
def request_too_large(e):
    return render_template('error.html',
        code=413,
        title="File Too Large",
        message="The file you're trying to upload exceeds the size limit.",
        gradient="linear-gradient(135deg, #f7768e, #bb9af7)",
        hue=320
    ), 413