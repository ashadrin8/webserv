const form = document.getElementById("form");

form.addEventListener("submit", function(event) {
	//skip the default browser behavior and follow json
    event.preventDefault();
	//checking if the event actually fired
    console.log("Form submitted!");
});

const input = document.getElementById("choice");
form.addEventListener("submit", function(event) {
	console.log(input.value);

	const value = input.value;

	fetch("/cookies/cookie.py", {
		method: "POST",
		headers: {
        	"Content-Type": "application/x-www-form-urlencoded"
    	},
    	body: "choice=" + encodeURIComponent(value) //safely encoding what the user typed
	});

	if (value === "alligator") {
		result.innerHTML = '<img src="/images/alligator.jpg" alt="alligator">';
	} else if (value === "strawberry") {
		result.innerHTML = '<img src="/images/strawberry.jpg" alt="strawberry">';
	} else if (value === "disappointment") {
		result.innerHTML = '<img src="/images/disappointment.jpg" alt="disappointment">';
	}
	else {
		result.innerHTML = "<p>no " + value + "</p>";
	}
	input.value = "";
});