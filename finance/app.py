import os
import string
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
    portfolio_info = []
    portfolio = db.execute(
        "SELECT symbol, SUM(shares) AS shares  FROM purchase WHERE user_id = ? GROUP BY symbol",
        session["user_id"],
    )
    rows = db.execute("SELECT * FROM purchase WHERE user_id = ?", session["user_id"])

    if len(rows) == 0:
        cash = db.execute("SELECT cash FROM users WHERE id = ?", session["user_id"])[0][
            "cash"
        ]
        total = cash
        return render_template("index.html", cash=usd(cash), total=usd(total))
    else:
        cash = db.execute("SELECT cash FROM users WHERE id = ?", session["user_id"])[0][
            "cash"
        ]
        total = cash
        for stock in portfolio:
            price = lookup(stock["symbol"])["price"]
            name = lookup(stock["symbol"])["name"]
            total_value = price * stock["shares"]
            total += total_value
            if stock["shares"] > 0:
                portfolio_info.append(
                    {
                        "symbol": stock["symbol"],
                        "name": name,
                        "shares": stock["shares"],
                        "price": usd(price),
                        "total": usd(total_value),
                    }
                )

        return render_template(
            "index.html", purchases=portfolio_info, cash=usd(cash), total=usd(total)
        )


@app.route("/buy", methods=["GET", "POST"])
@login_required
def buy():
    """Buy shares of stock"""
    if request.method == "POST":
        symbol = lookup(request.form.get("symbol"))

        if symbol is None or symbol is None:
            return apology("Symbol not found", 400)

        if request.form.get("shares") is None:
            return apology("Shares can´t be empty", 403)

        shares = request.form.get("shares")

        if not shares.isdigit() or int(shares) <= 0:
            return apology("inavlid number of shares", 400)

        shares = int(shares)

        cash = db.execute("SELECT cash FROM users WHERE id = ?", session["user_id"])[0][
            "cash"
        ]
        # verificar se tem dinhero
        if symbol["price"] * shares > cash:
            return apology("not enough money", 403)

        # comprar e atualizar o banco de dados e inserir no db purchase
        if symbol["price"] * shares < cash:
            n_cash = cash - symbol["price"] * shares
            db.execute(
                "UPDATE users SET cash = ? WHERE id = ?", n_cash, session["user_id"]
            )
            total = symbol["price"] * shares

            db.execute(
                "INSERT INTO purchase(user_id, symbol, name, shares, price, total) VALUES(?, ?, ?, ?, ?, ?)",
                session["user_id"],
                symbol["symbol"],
                symbol["name"],
                shares,
                symbol["price"],
                total,
            )
            db.execute(
                "INSERT INTO history(user_id, symbol, shares, price, transacted) VALUES(?, ?, ?, ?, datetime('now'))",
                session["user_id"],
                symbol["symbol"],
                shares,
                symbol["price"],
            )

        return redirect("/")
    else:
        return render_template("buy.html")


@app.route("/history")
@login_required
def history():
    """Show history of transactions"""
    port = db.execute("SELECT * FROM history WHERE user_id = ?", session["user_id"])

    for row in port:
        row_symbol = row["symbol"]
        row_shares = row["shares"]
        row_price = row["price"]
        row_date = row["transacted"]

    return render_template("history.html", rows=port)


@app.route("/login", methods=["GET", "POST"])
def login():
    """Log user in"""

    # Forget any user_id
    session.clear()

    # User reached route via POST (as by submitting a form via POST)
    if request.method == "POST":
        # Ensure username was submitted
        if not request.form.get("username"):
            return apology("must provide username", 403)

        # Ensure password was submitted
        elif not request.form.get("password"):
            return apology("must provide password", 403)

        # Query database for username
        rows = db.execute(
            "SELECT * FROM users WHERE username = ?", request.form.get("username")
        )

        # Ensure username exists and password is correct
        if len(rows) != 1 or not check_password_hash(
            rows[0]["hash"], request.form.get("password")
        ):
            return apology("invalid username and/or password", 403)

        # Remember which user has logged in
        session["user_id"] = rows[0]["id"]

        # Redirect user to home page
        return redirect("/")

    # User reached route via GET (as by clicking a link or via redirect)
    else:
        return render_template("login.html")


@app.route("/newpass", methods=["GET", "POST"])
@login_required
def newpass():
    if request.method == "POST":
        if request.form.get("newpass") != request.form.get("con_password"):
            return apology("password does not match", 400)
        if not any(char.isdigit() for char in request.form.get("newpass")):
            return apology("password must conatin digit", 400)

        if not any(char in string.punctuation for char in request.form.get("newpass")):
            return apology("password must conatin at least one symbol", 400)

        if not any(char.isalpha() for char in request.form.get("newpass")):
            return apology("password must contain at least one letter", 400)

        if len(request.form.get("newpass")) < 5:
            return apology("password must have at least 5 characters", 400)

        password_hash = generate_password_hash(
            request.form.get("newpass"), method="pbkdf2", salt_length=16
        )
        db.execute(
            "UPDATE users SET hash = ? WHERE id = ?", password_hash, session["user_id"]
        )
        session.clear()
        return redirect("/")
    else:
        return render_template("newpass.html")


@app.route("/addcash", methods=["GET", "POST"])
@login_required
def add_cash():
    if request.method == "POST":
        if not request.form.get("addcash").isdigit():
            return apology("Please insert a valid number", 400)
        else:
            cash = db.execute(
                "SELECT cash FROM users WHERE id = ?", session["user_id"]
            )[0]["cash"]
            new_cash = cash + float(request.form.get("addcash"))
            db.execute(
                "UPDATE users SET cash = ? WHERE id = ?", new_cash, session["user_id"]
            )
            return redirect("/")
    else:
        return render_template("addcash.html")


@app.route("/logout")
def logout():
    """Log user out"""

    # Forget any user_id
    session.clear()

    # Redirect user to login form
    return redirect("/")


@app.route("/quote", methods=["GET", "POST"])
@login_required
def quote():
    """Get stock quote."""
    if request.method == "POST":
        symbol = lookup(request.form.get("symbol"))

        if symbol is None:
            return apology("Symbol not found", 400)
        else:
            return render_template(
                "quoted.html",
                name=symbol["name"],
                price=usd(symbol["price"]),
                symbol=symbol["symbol"],
            )
    else:
        return render_template("quote.html")


@app.route("/register", methods=["GET", "POST"])
def register():
    """Register user"""
    if request.method == "POST":
        if not request.form.get("username"):
            return apology("must provide username", 400)

        # Ensure password was submitted
        elif not request.form.get("password"):
            return apology("must provide password", 400)

        elif not request.form.get("confirmation"):
            return apology("must provide password(again)", 400)

        if request.form.get("password") != request.form.get("confirmation"):
            return apology("password does not match!", 400)

        if not any(char.isdigit() for char in request.form.get("password")):
            return apology("password must conatin digit", 400)

        if not any(char in string.punctuation for char in request.form.get("password")):
            return apology("password must conatin at least one symbol", 400)

        if not any(char.isalpha() for char in request.form.get("password")):
            return apology("password must contain at least one letter", 400)

        if len(request.form.get("password")) < 5:
            return apology("password must have at least 5 characters", 400)

        if (
            len(
                db.execute(
                    "SELECT * FROM users WHERE username = ?",
                    request.form.get("username"),
                )
            )
            > 0
        ):
            return apology("Username already exist")

        password_hash = generate_password_hash(
            request.form.get("password"), method="pbkdf2", salt_length=16
        )

        db.execute(
            "INSERT INTO users (username, hash) VALUES (?, ?)",
            request.form.get("username"),
            password_hash,
        )

        return redirect("/")

    else:
        return render_template("register.html")


@app.route("/sell", methods=["GET", "POST"])
@login_required
def sell():
    """Sell shares of stock"""
    if request.method == "POST":
        symbol = request.form.get("symbol")
        shares = request.form.get("shares")

        if not symbol:
            return apology("Please select a stock", 403)
        if not shares.isdigit() or int(shares) == 0:
            return apology("Shares must be 1 or higher", 403)

        shares = int(shares)

        shares_owned = db.execute(
            "SELECT SUM(shares) AS shares FROM purchase WHERE user_id = ? AND symbol = ?",
            session["user_id"],
            symbol,
        )[0]["shares"]

        if not shares_owned:
            return apology("You don´t have enough shares", 403)

        if shares_owned >= shares:
            price = lookup(request.form.get("symbol"))

            e_shares = db.execute(
                "SELECT shares FROM purchase WHERE user_id = ? AND symbol = ?",
                session["user_id"],
                symbol,
            )[0]["shares"]
            n_shares = int(e_shares) - shares

            e_cash = db.execute(
                "SELECT cash FROM users WHERE id = ?", session["user_id"]
            )[0]["cash"]
            n_cash = float(e_cash) + price["price"] * shares
            n_total = float(
                db.execute(
                    "SELECT total FROM purchase WHERE user_id = ? AND symbol = ?",
                    session["user_id"],
                    symbol,
                )[0]["total"]
            ) - (shares * price["price"])

            db.execute(
                "UPDATE purchase SET shares = ?, total = ? WHERE user_id = ? AND symbol = ?",
                n_shares,
                n_total,
                session["user_id"],
                symbol,
            )
            db.execute(
                "UPDATE users SET cash = ? WHERE id = ?", n_cash, session["user_id"]
            )

            db.execute(
                "INSERT INTO sold (user_id, symbol, name, shares, price, total) VALUES(?, ?, ?, ?, ?, ?)",
                session["user_id"],
                price["symbol"],
                price["name"],
                shares,
                price["price"],
                (shares * price["price"]),
            )
            db.execute(
                "INSERT INTO history(user_id, symbol, shares, price, transacted) VALUES(?, ?, ?, ?, datetime('now'))",
                session["user_id"],
                price["symbol"],
                -shares,
                price["price"],
            )
            return redirect("/")
        if shares > shares_owned:
            return apology("You do´nt have enough shares", 400)

    else:
        db.execute("DELETE FROM purchase WHERE shares <= 0")
        symbol = db.execute(
            "SELECT DISTINCT symbol FROM purchase WHERE user_id = ? ORDER BY symbol",
            session["user_id"],
        )
        return render_template("sell.html", symbol=symbol)
