from flask import Flask, url_for

from .blueprints.api import router as logic_router
from .blueprints.error import router as error_router
from settings import settings

app = Flask(__name__)
app.register_blueprint(logic_router)
app.register_blueprint(error_router)

app.config['MAX_CONTENT_LENGTH'] = settings.MAX_CONTENT_LENGTH

# app.add_url_rule(
#     "/merge", endpoint=url_for("merge"), build_only=True
# )