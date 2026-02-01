const API = "http://localhost:9001";

async function login() {
    const username = document.getElementById("username").value;
    const password = document.getElementById("password").value;

    try {
        const res = await fetch(API + "/user/login", {
            method: "POST",
            headers: {"Content-Type": "application/json"},
            body: JSON.stringify({username, password})
        });

        const data = await res.json();

        if (data.success) {
            //showToast("Login successful ");
            setTimeout(() => {
                window.location.href = "/profile/" + username;
            }, 2200);
        } else {
            //showToast("Invalid username or password", true);
        }

    } catch (err) {
        //showToast("Server error", true);
        console.error(err);
    }
}


async function register() {
    const data = {
        username: document.getElementById("username").value,
        email: document.getElementById("email").value,
        password: document.getElementById("password").value,
        displayName: document.getElementById("displayName").value
    };
    //console.log("Sending JSON:", JSON.stringify(data));
    try {
        const res = await fetch(API + "/user/register", {
            method: "POST",
            headers: {"Content-Type": "application/json"},
            body: JSON.stringify(data)
        });
        const result = await res.json();
        //console.log("RESPONSE:", result);


        if (result.success) {
            showToast("Registration successful");

            // redirect to login page
            setTimeout(() => {
                window.location.href = "/";
            }, 2200);
        } else {
            showToast("Registration failed", true);
        }

    } catch (err) {
        showToast("Server error", true);
        console.error(err);
    }
}


async function updateName(username) {
    const displayName = document.getElementById("newName").value;

    const res = await fetch(API + `/user/${username}/displayname`, {
        method: "PUT",
        headers: {"Content-Type": "application/json"},
        body: JSON.stringify({displayName})
    });

    const result = await res.json();
    alert(JSON.stringify(result));
}

function showToast(message, isError = false) {
    const toast = document.getElementById("toast");
    toast.innerText = message;
    toast.className = "toast show" + (isError ? " error" : "");

    setTimeout(() => {
        toast.classList.remove("show");
    }, 2000);
}
