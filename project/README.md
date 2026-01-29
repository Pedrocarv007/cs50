# RECEITASCARV
#### Video Demo:  <URL https://youtu.be/X17zBq5MTZs>
#### Description:
1-First there is the index page which at the top of it we have a nav with the logo and 4 buttons.
In the nav bar we have a search button that searches the database for the recipe entered and returns the name of the recipes with photos in containers.
In the middle of the screen we have a slideshow that shows 3 recipes in an automatic loop (2.5seconds) that when we hover the mouse it stops and the name of the recipe appears but it also works as a manual loop if you press the buttons.
In the middle below we have a brief description and explanation of the site.
And at the end of the page we have the footer with the contact and social networks
SOCIAL NETWORKS AND CONTACT ARE FOR DEMONSTRATION ONLY.
And this is my layout except the middle of the page.

2-If we click on recipes, all the recipes entered in the database will appear in a mini container with the photo and name and an integrated link for each recipe

3-When searching for a recipe it will appear in the same container as the recipes but only with the recipes whose name was searched.

4-When you click on the login button, the page opens so you can log in or register.
To register your password must have at least 5 characters 1 symbol 1 number and a capital letter

5-When registering, the login is done automatically and the login button disappears. A photo appears to symbolize that you are logged in.
When hovering over the logged in photo, a dropdown will appear with
1- change password
2- add recipe
3- log out

When you press 1, you are redirected to a screen with two input fields. the first field checks your current password and the second updates the password if the current one is correct.

In 2 you are redirected to the page that adds recipes.
In the upper left corner we have the input of an image with its preview.
Next to it we have the name of the recipe
Below the number of people this recipe serves and the preparation time
At the bottom of the screen we have the ingredients and the preparation method

If you press log out your session will leave but all your data will be save for you when you log in again.

6-When entering the recipes you will be directed to a page identical to the page for adding the recipe but all inputs will be disabled and the fields filled with the data from the chosen recipe

7-
all The textarea tag have build in sistem that add indentation number every time you press enter.

8-
In my app.py I have several functions, the first is index:
it enters the database and takes everything from the bank but with limits of 3 recipes
Then go to HTML and these three recipes appear on the screen
search:
checks if the recipe requested by the user exists and if it does, it shows the user if not it sends a flash message saying that the recipe was not found
recipes:
searches all recipes in the database
register:
registers a new user and adds security parameters to the passwords such as hash, the password must have symbols and numbers
checks that there is no longer a user with that email and logs in automatically after registering
Login:
logs the user in when he enters certain values ​​that are in the database otherwise it says that there is no user for that entered value

log out:
logs the user out

change_pass:
checks the user input if the password that was entered is the same as the one in the database if yes updates the password if not shows incorrect password

add_recipe:
adds the recipe to the database only if the user is logged in
add the name of the image and not the image itself, the name of the recipe, the portions served, the preparation time, the ingredients and the preparation method
