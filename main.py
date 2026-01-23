from ui.web.app import app
from settings import settings

def main():
    app.run(settings.HOST, settings.PORT)

if __name__ == "__main__":
    main()