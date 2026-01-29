document.addEventListener('DOMContentLoaded', function() {
    var input = document.querySelector('#input_search');
    var label = document.querySelector('#label_search');

    // Add event listener for focus event
    input.addEventListener('focus', function() {
        console.log('input')
        label.classList.add('focused');
    });

    // Add event listener for blur event
    input.addEventListener('blur', function() {
        label.classList.remove('focused');
    });

    document.getElementById('image_input').addEventListener('change', function(e) {
      console.log("oi");
      if (document.getElementById('image_input').files.length === 0) {
         var image = document.getElementById('preview');
         image.style.display = 'none';
      } else {
         var reader = new FileReader();
         reader.onload = function(e) {
           document.getElementById('preview').src = e.target.result;
         }
         reader.readAsDataURL(e.target.files[0]);
         var input = document.getElementById('input_label_for_image');
         input.style.display = 'none';
         var image = document.getElementById('preview');
         image.classList.add('image_preview');
      }
     });
});




function showSlides(n) {

  let img_array = []
  let name_array = []
  let name_array_href = []
  let images = document.querySelectorAll('.slideshow-container img');
  let recipe_name = document.querySelectorAll('.recipe_name_hover a')

  for (let img of images) {
      img_array.push(img.src);
  }

  for (let name of recipe_name)
  {
    name_array.push(name.textContent);
    name_array_href.push(name.href);
  }

  if (n == 1)
  {

    let popImage = img_array.pop();
    img_array.unshift(popImage);

    let popname = name_array.pop();
    name_array.unshift(popname);

    let pophref = name_array_href.pop();
    name_array_href.unshift(pophref);

  }

  if (n == -1)
  {
    let shiftedImage = img_array.shift();
    img_array.push(shiftedImage);

    let shiftedname = name_array.shift();
    name_array.push(shiftedname);

    let shiftedhref = name_array_href.shift();
    name_array_href.push(shiftedhref);

  }

  for (let i = 0; i < img_array.length; i++)
  {
    images[i].src = img_array[i];
  }

  for (let i= 0; i < name_array.length; i++)
  {
    recipe_name[i].textContent = name_array[i];
  }

  for (let i = 0; i < name_array_href.length; i++)
  {
      recipe_name[i].href = name_array_href[i];
  }
}

function showname()
{



  let parentDiv = document.getElementById('slide_center');
  let name_recipe = document.getElementsByClassName('name_recipe')[0];
  let middleImg = document.getElementById('img_center');

  parentDiv.addEventListener('mouseover', function() {
    middleImg.style.display = 'none';
    name_recipe.style.display = 'block';
  });

  parentDiv.addEventListener('mouseout', function() {
    middleImg.style.display = 'block';
    name_recipe.style.display = 'none';
  });

}

let intervalId;

function startSlideshow() {
  intervalId = setInterval(function(){showSlides(1)}, 2500);

}

    function stopSlideshow() {
        clearInterval(intervalId);
    }



document.addEventListener('DOMContentLoaded', function() {
  let lineNumber = 2;
  let textarea = document.getElementById('ingredients');
  let enterpress = 0;


  textarea.addEventListener('click', function() {
      if (textarea.value.length == 0) {
        textarea.value += '1' + '- ';
      }
    });


  textarea.addEventListener('keydown', function(e) {
      if (e.key == 'Enter') {
          if (textarea.selectionStart < textarea.value.length) {
            e.preventDefault();
            textarea.selectionStart = textarea.value.length
          } else {
            if (enterpress == 1)
            {
              enterpress = 0;
            }
            e.preventDefault(); // prevent the default action
            enterpress = 1;
            let lineCount = textarea.value.split('\n').length;
            if (lineNumber > (lineCount-1)) {
              // a line was deleted
              lineNumber = lineCount;
            }
            lineNumber++;
            textarea.value += '\n' + lineNumber + '- ';

          }
      }
  });

});

document.addEventListener('DOMContentLoaded', function() {
  let lineNumber = 2;
  let textarea = document.getElementById('method_prep');
  let enterpress = 0;


  textarea.addEventListener('click', function() {
      if (textarea.value.length == 0) {
        textarea.value += '1' + '- ';
      }
    });


  textarea.addEventListener('keydown', function(e) {
      if (e.key == 'Enter') {
          if (textarea.selectionStart < textarea.value.length) {
            e.preventDefault();
            textarea.selectionStart = textarea.value.length
          } else {
            if (enterpress == 1)
            {
              enterpress = 0;
            }
            e.preventDefault(); // prevent the default action
            enterpress = 1;
            let lineCount = textarea.value.split('\n').length;
            if (lineNumber > (lineCount-1)) {
              // a line was deleted
              lineNumber = lineCount;
            }
            lineNumber++;
            textarea.value += '\n' + lineNumber + '- ';

          }
      }
  });

});
window.onload = function() {
    showname();

    startSlideshow()

    for (i = 0; i < 3; i++)
    {
      let divhouver = document.getElementsByClassName('mySlides')[i];


      divhouver.addEventListener('mouseover', stopSlideshow);
      divhouver.addEventListener('mouseout', startSlideshow);
    }

    let prev = document.getElementsByClassName('prev')[0];
    prev.addEventListener('mouseover', stopSlideshow);
    prev.addEventListener('mouseout', startSlideshow);

    let next = document.getElementsByClassName('next')[0];
    next.addEventListener('mouseover', stopSlideshow);
    next.addEventListener('mouseout', startSlideshow);


    let lineNumber = 1;
    let textarea = document.getElementById('ingredients');

    console.log(textarea);
    textarea.addEventListener('keydown', function(e) {
        if (e.key == 'Enter') {
            e.preventDefault(); // prevent the default action
            textarea.value += '\n' + lineNumber + ' ';
            lineNumber++;
        }
    });
}



