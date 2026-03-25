let selectedMovie = 0;
let selectedSeats = [];

function selectMovie(movie) {
    selectedMovie = movie;
    document.getElementById("seatSection").classList.remove("hidden");
    generateSeats();
}

function generateSeats() {
    const grid = document.getElementById("seatGrid");
    grid.innerHTML = "";
    selectedSeats = [];

    for (let i = 0; i < 50; i++) {
        const seat = document.createElement("div");
        seat.classList.add("seat");

        seat.addEventListener("click", () => {
            if (!seat.classList.contains("booked")) {
                seat.classList.toggle("selected");

                if (seat.classList.contains("selected"))
                    selectedSeats.push(i);
                else
                    selectedSeats = selectedSeats.filter(s => s !== i);
            }
        });

        grid.appendChild(seat);
    }
}

function confirmBooking() {

    if (selectedSeats.length === 0) {
        alert("Select at least one seat!");
        return;
    }

    let price = selectedMovie === 1 ? 150 :
                selectedMovie === 2 ? 180 : 200;

    let total = price * selectedSeats.length;

    document.getElementById("receipt").classList.remove("hidden");
    document.getElementById("receipt").innerHTML = `
        <h3>Booking Confirmed 🎉</h3>
        <p>Movie: ${selectedMovie}</p>
        <p>Seats: ${selectedSeats.join(", ")}</p>
        <p>Total: ₹${total}</p>
    `;
}