import os

from cs50 import SQL
from flask import Flask, flash, redirect, render_template, request, session
from flask_session import Session
from werkzeug.security import check_password_hash, generate_password_hash

from helpers import apology, login_required, lookup, usd

# Configure application
app = Flask(__name__)

# Custom filter
app.jinja_env.filters["usd"] = usd

# Configure session to use filesystem (instead of signed cookies)
app.config["SESSION_PERMANENT"] = False
app.config["SESSION_TYPE"] = "filesystem"
Session(app)

# Configure CS50 Library to use SQLite database
db = SQL("sqlite:///finance.db")


@app.after_request
def after_request(response):
    """Ensure responses aren't cached"""
    response.headers["Cache-Control"] = "no-cache, no-store, must-revalidate"
    response.headers["Expires"] = 0
    response.headers["Pragma"] = "no-cache"
    return response


@app.route("/")
@login_required
def index():
    """Show portfolio of stocks"""

    edit_mode = request.args.get("edit-mode")

    stockPortfolio = db.execute(
        "SELECT symbol, SUM(shares) AS 'shares' FROM transactions WHERE user_id = :user_id GROUP BY symbol HAVING SUM(shares) > 0",
        user_id=session['user_id'],
    )

    stockAccrual = 0.0
    for stock in stockPortfolio:
        currentPrice = lookup(stock['symbol'])['price']
        stock['price'] = currentPrice

        stockAccrual += float(currentPrice) * int(stock['shares'])

    rows = db.execute(
        "SELECT * FROM users WHERE id = :id",
        id=session["user_id"]
    )

    userCash = rows[0]["cash"]

    userTotalBalance = str(stockAccrual + float(userCash))

    return render_template("index.html", stockPortfolio=stockPortfolio, userCash=userCash, userTotalBalance=userTotalBalance,edit_mode=edit_mode)


@app.route("/buy", methods=["GET", "POST"])
@login_required
def buy():
    """Buy shares of stock"""

    # User reached route via POST (as by submitting a form via POST)
    if request.method == "POST":

        # Ensure ticker was submitted
        if not request.form.get("symbol") or not request.form.get("shares"):
            return apology("Ticker or shares were invalid")


        # Fetch data from API
        fetchedData = lookup(request.form.get("symbol"))

        # Ensure ticker is valid
        if fetchedData is None:
            return apology(f"Could not find {request.form.get("symbol")}")


        shares = request.form.get("shares")

        # Ensure shares is an integer
        if not shares.isnumeric():
            return apology("Invalid number of shares")


        # Ensure shares are more than one
        if int(shares) < 1:
            return apology("Invalid number of shares")


        rows = db.execute(
            "SELECT * FROM users WHERE id = :id",
            id=session["user_id"]
        )

        userBalance = rows[0]["cash"]

        purchaseAmount = float(fetchedData["price"]) * int(shares)

        if purchaseAmount > userBalance:
            return apology("Current balance insufficient for this transaction")


        logTransaction = db.execute(
            "INSERT INTO transactions (transaction_type,symbol,shares,price,user_id) VALUES(:transaction_type,:symbol,:shares,:price,:userid)",
            transaction_type="BUY",
            symbol=fetchedData["symbol"],
            shares=int(shares),
            price=fetchedData["price"],
            userid=session["user_id"]
        )

        if logTransaction is None:
            return apology("Somethign went wrong")


        updateUserBalance = db.execute(
            "UPDATE users SET cash = :cash WHERE id = :id",
            cash=userBalance - purchaseAmount,
            id=session["user_id"]
        )

        if updateUserBalance != 1:
            return apology("Somethign went wrong")


        flash("Purchase successfull!", "success")
        return redirect('/')

    # User reached route via GET (as by clicking a link or via redirect)
    else:
        return render_template("buy.html")


@app.route("/history")
@login_required
def history():

    transactions = db.execute(
        "SELECT * FROM transactions WHERE user_id = :user_id ORDER BY created_at DESC",
        user_id=session["user_id"]
    )

    return render_template("history.html", transactions=transactions)


@app.route("/login", methods=["GET", "POST"])
def login():
    """Log user in"""

    # Forget any user_id
    session.clear()

    # User reached route via POST (as by submitting a form via POST)
    if request.method == "POST":

        # Ensure username was submitted
        if not request.form.get("username"):
            return apology("must provide username")

        # Ensure password was submitted
        elif not request.form.get("password"):
            return apology("must provide password")

        # Query database for username
        rows = db.execute(
            "SELECT * FROM users WHERE username = ?", request.form.get("username")
        )
        # Ensure username exists and password is correct
        if len(rows) != 1 or not check_password_hash(
            rows[0]["hash"], request.form.get("password")
        ):
            return apology("invalid username and/or password")

        # Remember which user has logged in
        session["user_id"] = rows[0]["id"]

        # Remember user's username (substitute for user's name at the moment)
        session["username"] = rows[0]["username"]

        # Redirect user to home page
        return redirect("/")

    # User reached route via GET (as by clicking a link or via redirect)
    else:
        return render_template("login.html")


@app.route("/logout")
def logout():
    """Log user out"""

    # Forget any user_id
    session.clear()

    # Redirect user to login form
    return redirect("/")

@app.route("/account")
@login_required
def account():
    """Access account management page"""

    username = session["username"]
    return render_template("account.html",username = username)

@app.route("/change-password",methods=["GET","POST"])
@login_required
def change_password():
    """Change account's password"""

    if request.method == "POST":

        if not request.form.get("current_password") or not request.form.get("new_password") or not request.form.get("confirm_password"):

            return apology("All fields are required!")

        if not request.form.get("new_password") == request.form.get("confirm_password"):
            return apology("New password and confimation password do not match")

        rows = db.execute(
            "SELECT * FROM users WHERE id = :id",
            id = session["user_id"]
        )

        if not check_password_hash(rows[0]["hash"], request.form.get("current_password")):
            return apology("Current password is invalid. Please try again.")

        linesAffected = db.execute(
            "UPDATE users SET hash = :hash WHERE id = :id",
            hash= generate_password_hash(request.form.get("new_password")),
            id=session["user_id"]
        )

        if linesAffected != 1:
            return apology("Something went wrong. Please try again.")

        return apology("Password changed successfully!")

    else:
        return redirect("account")


@app.route("/quote", methods=["GET", "POST"])
@login_required
def quote():
    """Get stock quote."""

    if request.method == "POST":

        if not request.form.get("symbol"):
            return apology("must provide ticker")

        fetchedData = lookup(request.form.get("symbol"))
        if fetchedData is None:
            return apology("Incorrect symbol")

        return render_template("quoted.html", fetchedData=fetchedData)

    else:
        return render_template("quote.html")


@app.route("/register", methods=["GET", "POST"])
def register():
    """Register user"""
    # Forget any user_id
    session.clear()

    # User reached route via POST (as by submitting a form via POST)
    if request.method == "POST":

        # Ensure username was submitted
        if not request.form.get("username"):
            return apology("must provide username")

        # Ensure password was submitted
        elif not request.form.get("password"):
            return apology("must provide password")

        # Ensure confirmation password was submitted
        elif not request.form.get("confirmation"):
            return apology("must provide confirmation password")

        if request.form.get("password") != request.form.get("confirmation"):
            return apology("Password and confirmation password should match")

        # Insert new user into database
        try:
            newUserId = db.execute(
                "INSERT INTO users (username,hash) VALUES(:username,:hash)",
                username=request.form.get("username"),
                hash=generate_password_hash(request.form.get("password"))
            )
        except (ValueError) as e:
            return apology("Username unavailable")

        # Ensure user created successfully
        if newUserId is None:
            return apology("Something went wrong", 400)

        # Cache registered user in session
        session["user_id"] = newUserId

        # Redirect user to home page
        return redirect("/")

    # User reached route via GET (as by clicking a link or via redirect)
    else:
        return render_template("register.html")


@app.route("/sell", methods=["GET", "POST"])
@login_required
def sell():
    """Sell shares of stock"""

    if request.method == "POST":

        selectedStock = request.form.get("symbol")
        sharesToBeSold = request.form.get("shares")

        if sharesToBeSold is None or selectedStock is None:
            return apology("Ticker or shares were invalid")

        if not sharesToBeSold.isnumeric():
            return apology("Invalid number of shares")

        if int(sharesToBeSold) < 1:
            return apology("Invalid number of shares")

        rows = db.execute(
            "SELECT symbol, SUM(shares) AS 'shares' FROM transactions WHERE user_id = :user_id AND symbol = :symbol GROUP BY symbol HAVING SUM(shares) > 0",
            symbol=selectedStock,
            user_id=session['user_id']
        )

        if len(rows) != 1:
            return apology(f"{selectedStock} not found in your portfolio")

        availableShares = int(rows[0]['shares'])
        if availableShares < int(sharesToBeSold):
            return apology("You do not have enough shares for thsi transaction")

        fetchStock = lookup(selectedStock)
        stockPrice = fetchStock['price']
        logTransaction = db.execute(
            "INSERT INTO transactions (transaction_type,symbol,shares,price,user_id) VALUES(:transaction_type,:symbol,:shares,:price,:userid)",
            transaction_type="SELL",
            symbol=selectedStock,
            shares=int(sharesToBeSold) * -1,
            price=float(stockPrice),
            userid=session["user_id"]
        )

        if logTransaction is None:
            return apology("Something went wrong")

        dbUserCash = db.execute(
            "SELECT cash FROM users WHERE id = :id",
            id=session["user_id"]
        )

        userBalance = dbUserCash[0]["cash"]
        sellRevenue = int(sharesToBeSold) * float(stockPrice)

        updateUserBalance = db.execute(
            "UPDATE users SET cash = :cash WHERE id = :id",
            cash=userBalance + sellRevenue,
            id=session["user_id"]
        )

        if updateUserBalance != 1:
            return apology("Something went wrong")

        flash("Sell successfull!")
        return redirect('/')

    else:

        stockPortfolio = db.execute(
            "SELECT symbol FROM transactions GROUP BY symbol HAVING SUM(shares) > 0"
        )

        return render_template("sell.html", stockPortfolio=stockPortfolio)
