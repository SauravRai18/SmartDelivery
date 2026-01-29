window.foodItems = [];

// Login
function login() {
    const username = document.getElementById("username").value;
    const password = document.getElementById("password").value;

    fetch("/login", {
        method: "POST",
        headers: { "Content-Type": "application/x-www-form-urlencoded" },
        body: `username=${username}&password=${password}`
    })
    .then(res => res.json())
    .then(data => {
        if(data.success) {
            showStorePage();
        } else {
            document.getElementById("message").innerText = "Invalid username or password";
        }
    })
    .catch(err => console.error(err));
}

// Show store menu
function showStorePage() {
    document.getElementById("loginPage").classList.add("hidden");
    document.getElementById("storePage").classList.remove("hidden");

    fetch("/menu")
    .then(res => res.json())
    .then(data => {
        window.foodItems = data;
        const list = document.getElementById("foodList");
        list.innerHTML = "";
        data.forEach((item, index) => {
            const li = document.createElement("li");
            li.innerHTML = `${item.name} - ₹${item.price} <button onclick="addToCart(${index})">Add to Cart</button>`;
            list.appendChild(li);
        });
    });
}

// Add to cart + simulate order progress
function addToCart(index) {
    const item = window.foodItems[index];

    fetch("/order", {
        method: "POST",
        headers: { "Content-Type": "application/json" },
        body: JSON.stringify(item)
    })
    .then(res => res.json())
    .then(data => {
        const ordersDiv = document.getElementById("orders");
        const div = document.createElement("div");
        div.id = "order-" + data.id;
        div.innerText = `Order ${data.id} (${data.name}): ${data.status}`;
        ordersDiv.appendChild(div);

        // Simulate progress
        setTimeout(() => { div.innerText = `Order ${data.id} (${data.name}): Preparing`; }, 2000);
        setTimeout(() => { div.innerText = `Order ${data.id} (${data.name}): On the way`; }, 5000);
        setTimeout(() => { div.innerText = `Order ${data.id} (${data.name}): Delivered`; }, 8000);

        alert(`Order received: ${data.name} (Order ID: ${data.id})`);
    });
}
