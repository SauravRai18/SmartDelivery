# Smart Delivery Simulation

A full-stack **Food Delivery Simulation** project with login, menu, mock payment, and real-time order progress. Built in **C++ backend** with **HTML/CSS/JS frontend**.

---

## Features

- User login (mock authentication)
- Display food menu dynamically
- Add items to cart
- **Mock payment** before processing order
- Order status progresses automatically:  
  `Payment Done → Preparing → On the way → Delivered`
- Frontend shows **live order status** updates
- Modular C++ backend with threads and mutex for safe order processing
- Professional, responsive UI with grid layout for menu and card-style orders

---

## Tech Stack

- **Backend:** C++ (`httplib`, `nlohmann/json`)  
- **Frontend:** HTML, CSS, JavaScript  
- **Threading:** `std::thread` + `std::mutex` for order processing simulation  
- **JSON:** Used for API communication between frontend & backend

---

## Folder Structure

