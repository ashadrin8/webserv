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