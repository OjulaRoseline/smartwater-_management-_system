-- database/schema.sql

-- Table to store water level readings
CREATE TABLE IF NOT EXISTS water_readings (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    timestamp DATETIME DEFAULT CURRENT_TIMESTAMP,
    tank_level INTEGER NOT NULL,      -- 0 to 100 percentage
    flow_rate FLOAT DEFAULT 0.0,      -- Liters per minute
    status TEXT DEFAULT 'Normal'      -- 'Normal', 'Low', 'Critical'
);

-- Table to store system alerts
CREATE TABLE IF NOT EXISTS system_alerts (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    alert_time DATETIME DEFAULT CURRENT_TIMESTAMP,
    message TEXT,
    severity TEXT
);