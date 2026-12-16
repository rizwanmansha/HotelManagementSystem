// HOTEL GRANDE - THEME SYSTEM

const themeToggle = document.getElementById("theme-toggle");

// Check saved theme or system preference
const savedTheme = localStorage.getItem("hotel-theme");

if (savedTheme) {
    document.documentElement.setAttribute("data-theme", savedTheme);
} else {
    const systemDarkMode = window.matchMedia("(prefers-color-scheme: dark)").matches;

    document.documentElement.setAttribute(
        "data-theme",
        systemDarkMode ? "dark" : "light"
    );
}

// Update button icon
function updateThemeIcon() {
    const currentTheme = document.documentElement.getAttribute("data-theme");

    themeToggle.textContent = currentTheme === "dark" ? "☀️" : "🌙";
}

updateThemeIcon();

// Toggle theme on button click
themeToggle.addEventListener("click", function () {
    const currentTheme = document.documentElement.getAttribute("data-theme");

    const newTheme = currentTheme === "dark" ? "light" : "dark";

    document.documentElement.setAttribute("data-theme", newTheme);

    localStorage.setItem("hotel-theme", newTheme);

    updateThemeIcon();
});
// HOTEL GRANDE - BOOKING SYSTEM

const bookingForm = document.getElementById("booking-form");

if (bookingForm) {

    const checkIn = document.getElementById("check-in");
    const checkOut = document.getElementById("check-out");

    const today = new Date();
    const todayString = today.toISOString().split("T")[0];

    checkIn.min = todayString;
    checkOut.min = todayString;

    checkIn.addEventListener("change", function () {
        checkOut.min = checkIn.value;

        if (checkOut.value && checkOut.value <= checkIn.value) {
            checkOut.value = "";
        }
    });

    bookingForm.addEventListener("submit", function (event) {

        event.preventDefault();

        const name = document.getElementById("full-name").value.trim();
        const email = document.getElementById("email").value.trim();
        const phone = document.getElementById("phone").value.trim();
        const room = document.getElementById("room-type").value;
        const guests = document.getElementById("guests").value;
        const requests = document.getElementById("requests").value;

        const arrival = checkIn.value;
        const departure = checkOut.value;

        const message = document.getElementById("booking-message");

        if (departure <= arrival) {
            message.style.color = "red";
            message.textContent = "Check-out date must be after check-in date.";
            return;
        }

        const prices = {
            "Deluxe Room": 5000,
            "Comfort Guest Room": 4000,
            "Premium Suite": 7000
        };

        const nights = Math.round(
            (new Date(departure + "T00:00:00") -
             new Date(arrival + "T00:00:00")) / 86400000
        );

        const totalPrice = prices[room] * nights;

        const booking = {
            id: Date.now(),
            name,
            email,
            phone,
            room,
            guests,
            checkIn: arrival,
            checkOut: departure,
            nights,
            totalPrice,
            requests,
            status: "Pending"
        };

        const bookings = JSON.parse(
            localStorage.getItem("hotelBookings") || "[]"
        );

        bookings.push(booking);

        localStorage.setItem(
            "hotelBookings",
            JSON.stringify(bookings)
        );

        message.style.color = "green";

        message.innerHTML = `
            Booking submitted successfully!<br>
            Booking ID: ${booking.id}<br>
            Total Amount: PKR ${totalPrice.toLocaleString()}<br>
            Status: Pending
        `;

        bookingForm.reset();

    });

}
// ===================================
// SHOW / HIDE PASSWORD
// ===================================

document.querySelectorAll(".password-toggle").forEach(button => {
    button.addEventListener("click", function () {
        const targetId = this.getAttribute("data-target");
        const passwordInput = document.getElementById(targetId);

        if (passwordInput.type === "password") {
            passwordInput.type = "text";
            this.textContent = "Hide";
        } else {
            passwordInput.type = "password";
            this.textContent = "Show";
        }
    });
});


// ===================================
// USER REGISTRATION
// ===================================

const registerForm = document.getElementById("register-form");

if (registerForm) {
    registerForm.addEventListener("submit", function (event) {
        event.preventDefault();

        const name = document.getElementById("register-name").value.trim();
        const email = document.getElementById("register-email").value.trim().toLowerCase();
        const phone = document.getElementById("register-phone").value.trim();
        const password = document.getElementById("register-password").value;
        const confirmPassword = document.getElementById("confirm-password").value;
        const message = document.getElementById("register-message");

        if (password !== confirmPassword) {
            message.style.color = "red";
            message.textContent = "Passwords do not match!";
            return;
        }

        let users = JSON.parse(localStorage.getItem("hotelUsers") || "[]");

        const existingUser = users.find(user => user.email === email);

        if (existingUser) {
            message.style.color = "red";
            message.textContent = "This email is already registered!";
            return;
        }

        const newUser = {
            name,
            email,
            phone,
            password
        };

        users.push(newUser);

        localStorage.setItem("hotelUsers", JSON.stringify(users));

        message.style.color = "green";
        message.textContent = "Registration successful! You can now login.";

        registerForm.reset();
    });
}


// ===================================
// USER LOGIN
// ===================================

const loginForm = document.getElementById("login-form");

if (loginForm) {
    loginForm.addEventListener("submit", function (event) {
        event.preventDefault();

        const email = document.getElementById("login-email").value.trim().toLowerCase();
        const password = document.getElementById("login-password").value;
        const message = document.getElementById("login-message");

        const users = JSON.parse(localStorage.getItem("hotelUsers") || "[]");

        const user = users.find(
            user => user.email === email && user.password === password
        );

        if (user) {
            localStorage.setItem("currentHotelUser", JSON.stringify({
                name: user.name,
                email: user.email,
                phone: user.phone
            }));
            updateNavbarAuth();

            message.style.color = "green";
            message.textContent = "Login successful! Welcome, " + user.name + ".";

        } else {
            message.style.color = "red";
            message.textContent = "Invalid email or password!";
        }
    });
}
// ===================================
// MY BOOKINGS PAGE
// ===================================

const bookingsContainer = document.getElementById("bookings-container");

if (bookingsContainer) {

    const currentUser = JSON.parse(
        localStorage.getItem("currentHotelUser") || "null"
    );

    const welcomeMessage = document.getElementById("welcome-message");

    if (!currentUser) {

        welcomeMessage.textContent = "Please login to view your bookings.";

        bookingsContainer.innerHTML = `
            <div class="no-bookings">
                <h3>You are not logged in!</h3>
                <p>Please login to see your reservations.</p>
                <br>
                <a href="login.html" class="nav-button">Login Now</a>
            </div>
        `;

    } else {

        welcomeMessage.textContent = "Welcome, " + currentUser.name + "!";

        const allBookings = JSON.parse(
            localStorage.getItem("hotelBookings") || "[]"
        );

        const userBookings = allBookings.filter(
            booking => booking.email.toLowerCase() === currentUser.email.toLowerCase()
        );

        if (userBookings.length === 0) {

            bookingsContainer.innerHTML = `
                <div class="no-bookings">
                    <h3>No Bookings Found</h3>
                    <p>You haven't made any reservations yet.</p>
                    <br>
                    <a href="rooms.html" class="nav-button">Explore Rooms</a>
                </div>
            `;

        } else {

            bookingsContainer.innerHTML = userBookings.map(booking => `
                <div class="booking-card">

                    <h3>${booking.room}</h3>

                    <p><strong>Booking ID:</strong> ${booking.id}</p>

                    <p><strong>Guest Name:</strong> ${booking.name}</p>

                    <p><strong>Email:</strong> ${booking.email}</p>

                    <p><strong>Check-in:</strong> ${booking.checkIn}</p>

                    <p><strong>Check-out:</strong> ${booking.checkOut}</p>

                    <p><strong>Guests:</strong> ${booking.guests}</p>

                    <p><strong>Total Nights:</strong> ${booking.nights}</p>

                    <p><strong>Total Amount:</strong> PKR ${Number(booking.totalPrice).toLocaleString()}</p>

                    <p><strong>Status:</strong>
                        <span class="booking-status">${booking.status}</span>
                    </p>

                </div>
            `).join("");

        }
    }
}
// ===================================
// DYNAMIC MY BOOKINGS NAVBAR LINK
// ===================================

const currentUserForNav = JSON.parse(
    localStorage.getItem("currentHotelUser") || "null"
);

const navbar = document.querySelector(".navbar nav");

if (navbar && currentUserForNav) {

    const existingLink = navbar.querySelector(
        'a[href="my-bookings.html"]'
    );

    if (!existingLink) {
        const bookingsLink = document.createElement("a");

        bookingsLink.href = "my-bookings.html";
        bookingsLink.textContent = "My Bookings";

        navbar.appendChild(bookingsLink);
    }
}
// ===================================
// UPDATE NAVBAR AFTER LOGIN
// ===================================

function updateNavbarAuth() {

    const currentUser = JSON.parse(
        localStorage.getItem("currentHotelUser") || "null"
    );

    const loginLink = document.querySelector(".login-link");
    const registerLink = document.querySelector(".register-link");
    const navActions = document.querySelector(".nav-actions");

    if (currentUser) {

        if (loginLink) loginLink.style.display = "none";
        if (registerLink) registerLink.style.display = "none";

        if (navActions && !document.getElementById("logout-button")) {

            const logoutButton = document.createElement("button");

            logoutButton.id = "logout-button";
            logoutButton.textContent = "Logout";
            logoutButton.className = "register-link";

            logoutButton.onclick = function () {
                localStorage.removeItem("currentHotelUser");
                window.location.href = "index.html";
            };

            navActions.appendChild(logoutButton);
        }

    } else {

        if (loginLink) loginLink.style.display = "inline";
        if (registerLink) registerLink.style.display = "inline";

        const logoutButton = document.getElementById("logout-button");

        if (logoutButton) logoutButton.remove();
    }
}

updateNavbarAuth();
// ===================================
// ADMIN DASHBOARD FUNCTIONALITY
// ===================================

const adminTable = document.getElementById("admin-bookings-table");

if (adminTable) {

    function loadAdminDashboard() {

        const bookings = JSON.parse(
            localStorage.getItem("hotelBookings") || "[]"
        );

        const users = JSON.parse(
            localStorage.getItem("hotelUsers") || "[]"
        );

        // Dashboard Statistics

        document.getElementById("total-bookings").textContent =
            bookings.length;

        document.getElementById("total-customers").textContent =
            users.length;

        const revenue = bookings
            .filter(booking => booking.status === "Confirmed")
            .reduce((total, booking) => total + Number(booking.totalPrice), 0);

        document.getElementById("total-revenue").textContent =
            "PKR " + revenue.toLocaleString();

        const pending = bookings.filter(
            booking => booking.status === "Pending"
        ).length;

        document.getElementById("pending-bookings").textContent =
            pending;


        // Display All Bookings

        if (bookings.length === 0) {

            adminTable.innerHTML = `
                <tr>
                    <td colspan="8">No bookings available.</td>
                </tr>
            `;

            return;
        }

        adminTable.innerHTML = bookings.map(booking => `

            <tr>

                <td>${booking.id}</td>

                <td>${booking.name}</td>

                <td>${booking.room}</td>

                <td>${booking.checkIn}</td>

                <td>${booking.checkOut}</td>

                <td>PKR ${Number(booking.totalPrice).toLocaleString()}</td>

                <td>
                    <select onchange="updateBookingStatus(${booking.id}, this.value)">
                        <option value="Pending" ${booking.status === "Pending" ? "selected" : ""}>Pending</option>
                        <option value="Confirmed" ${booking.status === "Confirmed" ? "selected" : ""}>Confirmed</option>
                        <option value="Cancelled" ${booking.status === "Cancelled" ? "selected" : ""}>Cancelled</option>
                    </select>
                </td>

                <td>
                    <button onclick="deleteBooking(${booking.id})">
                        Delete
                    </button>
                </td>

            </tr>

        `).join("");
    }


    // Update Booking Status

    window.updateBookingStatus = function(id, status) {

        let bookings = JSON.parse(
            localStorage.getItem("hotelBookings") || "[]"
        );

        bookings = bookings.map(booking => {

            if (booking.id === id) {
                booking.status = status;
            }

            return booking;
        });

        localStorage.setItem("hotelBookings", JSON.stringify(bookings));

        loadAdminDashboard();
    };


    // Delete Booking

    window.deleteBooking = function(id) {

        if (!confirm("Are you sure you want to delete this booking?")) {
            return;
        }

        let bookings = JSON.parse(
            localStorage.getItem("hotelBookings") || "[]"
        );

        bookings = bookings.filter(booking => booking.id !== id);

        localStorage.setItem("hotelBookings", JSON.stringify(bookings));

        loadAdminDashboard();
    };


    loadAdminDashboard();
}