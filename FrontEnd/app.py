from flask import Flask, render_template, request, redirect
import requests

API_BASE = "http://localhost:9001"

app = Flask(__name__)

@app.route("/")
def login_page():
    return render_template("login.html")

@app.route("/register")
def register_page():
    return render_template("register.html")

@app.route("/profile/<username>")
def profile_page(username):
    r = requests.get(f"{API_BASE}/user/{username}")
    data = r.json()
    return render_template("profile.html", user=data, username=username)

if __name__ == "__main__":
    app.run(port=5000, debug=True)
