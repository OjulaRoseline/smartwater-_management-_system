// Function to update the UI elements
function updateDashboard(level, status) {
    // Update the text
    document.getElementById('level-text').innerText = level + "%";
    document.getElementById('pump-status').innerText = status;
    
    // Update the color of the status
    const statusEl = document.getElementById('pump-status');
    statusEl.className = status === "ON" ? "status-on" : "status-off";

    // Update the water tank visual height
    document.getElementById('water-fill').style.height = level + "%";
}

// Simulate fetching data every 3 seconds
setInterval(() => {
    // This is where we will eventually fetch from http://localhost:8080/api/status
    const mockLevel = Math.floor(Math.random() * 100);
    const mockStatus = mockLevel < 20 ? "ON" : "OFF";
    
    updateDashboard(mockLevel, mockStatus);
}, 3000);

console.log("Water System Script Loaded.");