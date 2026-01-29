from cs50 import SQL
from flask import Flask, flash, redirect, render_template, request, session
from flask_session import Session
from werkzeug.security import check_password_hash, generate_password_hash
import string
import time
import os

# Configure application
app = Flask(__name__)

# Configure session to use filesystem (instead of signed cookies)
app.config["SESSION_PERMANENT"] = False
app.config["SESSION_TYPE"] = "filesystem"
Session(app)

# Configure CS50 Library to use SQLite database
db = SQL("sqlite:///receitascarv.db")


@app.after_request
def after_request(response):
    """Ensure responses aren't cached"""
    response.headers["Cache-Control"] = "no-cache, no-store, must-revalidate"
    response.headers["Expires"] = 0
    response.headers["Pragma"] = "no-cache"
    return response




@app.route("/")
def index():
    images = db.execute("SELECT * FROM recipe LIMIT 3")
    if len(images) >= 3:
        image1 = images[0]['image']
        image2 = images[1]['image']
        image3 = images[2]['image']
        image_name1 = images[0]['name']
        image_name2 = images[1]['name']
        image_name3 = images[2]['name']
    else:
        # Handle the case where there are less than 3 images
        pass

    return render_template("index.html", image1=image1, image2=image2, image3=image3, image_name1=image_name1, image_name2=image_name2,image_name3=image_name3)

@app.route("/search", methods=["GET", "POST"])
def search():
    if request.method == "POST":
        search = request.form.get("input_search")
        recipe = db.execute("SELECT * FROM recipe WHERE name like ?", '%' + search + '%')
        session['search'] = search

        if len(recipe) <= 0:
            flash('RECIPE NOT FOUND')
            images = db.execute("SELECT * FROM recipe LIMIT 3")
            if len(images) >= 3:
                image1 = images[0]['image']
                image2 = images[1]['image']
                image3 = images[2]['image']
                image_name1 = images[0]['name']
                image_name2 = images[1]['name']
                image_name3 = images[2]['name']
            else:
                # Handle the case where there are less than 3 images
                pass

            return render_template("index.html", image1=image1, image2=image2, image3=image3, image_name1=image_name1, image_name2=image_name2,image_name3=image_name3)



        return render_template("recipes.html",rows = recipe)


    else:
        search = session.get('search')
        name = request.args.get('name')
        if not search and not name:
            return render_template("/")
        else:
            if name:
                session['search'] = name

            search = session.get('search')
            if search:
                recipe = db.execute("SELECT * FROM recipe WHERE name like ?", '%' + search + '%' )

                return render_template("recipe.html",image=recipe[0]["image"],name=recipe[0]["name"],portions=recipe[0]["portion"], prep_time=recipe[0]["prep_time"], ingredients=recipe[0]["ingredient"], method_prep=recipe[0]["method_prep"])

@app.route("/recipes")
def recipes():
    recipe = db.execute("SELECT * FROM recipe")
    return render_template("recipes.html",rows = recipe)


@app.route("/register", methods=["GET", "POST"])
def register():
    if request.method == "POST":
            if not request.form.get("email"):
                flash('Must contain Email')
                return render_template("/login.html",)

            # Ensure password was submittedc
            elif not request.form.get("password"):
                flash('Must contain Password')
                return render_template("/login.html")

            elif not request.form.get("re-password"):
                flash('Must Repeat password')
                return render_template("/login.html")

            if request.form.get("password") != request.form.get("re-password"):
                flash('Password does not match')
                return render_template("/login.html")

            if not any(char.isdigit() for char in request.form.get("password")):
                flash('Password must contain at least 1 digit')
                return render_template("/login.html")

            if not any(char in string.punctuation for char in request.form.get("password")):
                flash('Password must contain at least 1 symbol')
                return render_template("/login.html")

            if not any(char.isalpha() for char in request.form.get("password")):
                flash('Password must at least have 1 capital letter')
                return render_template("/login.html")

            if len(request.form.get("password")) < 5:
                flash('Password must be at least 5 character long')
                return render_template("/login.html")

            if len(db.execute("SELECT * FROM users WHERE email = ?",request.form.get("email")))> 0:
                flash('Email already register')
                return render_template("/login.html")

            password_hash = generate_password_hash(request.form.get("password"), method="pbkdf2", salt_length=16)

            db.execute("INSERT INTO users (email, password) VALUES (?, ?)",request.form.get("email"),password_hash,)

            rows = db.execute("SELECT * FROM users WHERE email = ?", request.form.get("email"))
            session["user_id"] = rows[0]["id"]

            flash('Successfully registered')

            return redirect("/")

    else:
        return render_template("login.html")


@app.route("/login", methods=["GET", "POST"])
def login():
        # User reached route via POST (as by submitting a form via POST)
    if request.method == "POST":
        # Ensure username was submitted
        if not request.form.get("email"):
            flash('Must provide Email')
            return render_template("login.html")


        # Ensure password was submitted
        elif not request.form.get("password"):
            flash('Must provide Password')
            return render_template("login.html")

        # Query database for username
        rows = db.execute(
            "SELECT * FROM users WHERE email = ?", request.form.get("email")
        )

        # Ensure username exists and password is correct
        if len(rows) != 1 or not check_password_hash(
            rows[0]["password"], request.form.get("password")
        ):
            flash('Email and/or password are incorret')
            return render_template("login.html")

        # Remember which user has logged in
        session["user_id"] = rows[0]["id"]

        flash('Logged in successfully')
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

    flash('Logged out successfully')
    # Redirect user to login form
    return redirect("/")


@app.route("/changepass", methods=["GET", "POST"])
def change_pass():
    if request.method == "POST":
        current = request.form.get("pass")
        new = generate_password_hash(request.form.get("new_pass"), method="pbkdf2", salt_length=16)
        data_pass = db.execute("SELECT password FROM users WHERE id = ? ", session['user_id'])[0]

        if check_password_hash(current, data_pass) == False:
            flash('Password incorrect!!!')
            return render_template("changepass.html")
        else:
            db.execute("UPDATE users SET password = ? WHERE id = ?",new, session['user_id'] )
            flash('Password UPDATED!!!')
            return render_template("changepass.html")
    else:
        return render_template("changepass.html")


@app.route("/add_recipe", methods=["GET", "POST"])
def add_recipes():
    if request.method == "POST":
        if 'image' in request.files:
            image = request.files['image']
            timestamp = str(time.time())
            new_file_name = 'image' + timestamp + '.jpg'

            save_path = os.path.join(app.root_path, 'static/upload', new_file_name)
            image.save(save_path)
            flash('Your recipe has been submitted successfully')

            name = request.form.get("name")
            portion = request.form.get("portions")
            prep_time = request.form.get("prep_time")
            ingredients = request.form.get("ingredients")
            method_prep = request.form.get("method_prep")

            db.execute("INSERT INTO recipe(name, portion, prep_time, ingredient, method_prep, image) values(?, ?, ?, ?, ?, ?)",name, portion, prep_time, ingredients, method_prep, new_file_name)

            return render_template("add_recipe.html")
    else:
        return render_template("add_recipe.html")


