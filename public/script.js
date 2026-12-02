const form = document.getElementById("form"); //document - browser's built-in name for the HTML page currently open

form.addEventListener("submit", function(event) { 
	//skip the default browser behavior and follow json
    event.preventDefault();
	//checking if the event actually fired
    console.log("Form submitted!");
});

const input = document.getElementById("choice");
const visitNumber = document.getElementById("visit-number");
const greeting = document.getElementById("greeting");
const lastChoice = document.getElementById("last-choice");
const lastLine = document.getElementById("last-line");

async function loadSession() {
    const response = await fetch("/cookies/cookie.py");
    const session = await response.json();

    visitNumber.textContent = session.visits;
    greeting.textContent = session.greeting;
    lastChoice.textContent = session.previous_choice;
	lastLine.hidden = !session.previous_choice; //if no prevoius choice, it doesn't get printed
}

loadSession();


form.addEventListener("submit", async function(event) { //async allows the handler to wait for the server
	console.log(input.value);

	const value = input.value;

	const response = await fetch("/cookies/cookie.py", { //await - waiting for the server's reply
		method: "POST",
		headers: {
        	"Content-Type": "application/x-www-form-urlencoded"
    	},
    	body: "choice=" + encodeURIComponent(value) //safely encoding what the user typed
	});

	console.log(response.status) //prints the server's http status
	//console - F12 or ctrl+shift+j
	
	const session = await response.json();
	console.log(session);
	visitNumber.textContent = session.visits;

	greeting.textContent = session.greeting;
	lastChoice.textContent = session.previous_choice;
	lastLine.hidden = !session.previous_choice;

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