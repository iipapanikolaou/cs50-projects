import os

from cs50 import SQL
from flask import Flask, flash, jsonify, redirect, render_template, request, session

# Configure application
app = Flask(__name__)

# Ensure templates are auto-reloaded
app.config["TEMPLATES_AUTO_RELOAD"] = True

# Configure CS50 Library to use SQLite database
db = SQL("sqlite:///birthdays.db")


@app.after_request
def after_request(response):
    """Ensure responses aren't cached"""
    response.headers["Cache-Control"] = "no-cache, no-store, must-revalidate"
    response.headers["Expires"] = 0
    response.headers["Pragma"] = "no-cache"
    return response


@app.route("/", methods=["GET", "POST"])
def index():
    if request.method == "POST":
        if "deleteBirthday" in request.form:
            name = request.form.get("currentName")
            db.execute("DELETE FROM birthdays WHERE name = ?", name)
        elif "addBirthday" in request.form:
            name = request.form.get("name")
            date = request.form.get("birthday")
            day = date.split("/")[0]
            month = date.split("/")[1]
            db.execute("INSERT INTO birthdays (name,day,month) VALUES(?,?,?)", name, day, month)

        elif "editBirthday" in request.form:
            name = request.form.get("currentName")
            date = request.form.get("currentDate")
            day = date.split("/")[0]
            month = date.split("/")[1]
            db.execute("UPDATE birthdays SET day = ?,month = ? WHERE name = ?", day, month, name)

        return redirect("/")

    else:

        birthdays = db.execute("SELECT name,day,month FROM birthdays")
        return render_template("index.html", birthdays=birthdays)
