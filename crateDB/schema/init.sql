-- schema/init.sql (CrateDB-friendly)

CREATE SCHEMA IF NOT EXISTS fast_pipe;

CREATE TABLE IF NOT EXISTS fast_pipe.hospital (
    hospital_id TEXT PRIMARY KEY,
    locat TEXT,
    phone TEXT
);

CREATE TABLE IF NOT EXISTS fast_pipe.doctors (
    doctor_id TEXT PRIMARY KEY,
    hospital_id TEXT,
    full_name TEXT,
    speciality TEXT,
    phone TEXT
);

CREATE TABLE IF NOT EXISTS fast_pipe.patient (
    patient_id TEXT PRIMARY KEY,
    patient_name TEXT,
    phone TEXT,
    gov_id TEXT
);

CREATE TABLE IF NOT EXISTS fast_pipe.device (
    device_id TEXT PRIMARY KEY,
    device_name TEXT,
    device_type TEXT,
    device_status BOOLEAN
);

CREATE TABLE IF NOT EXISTS fast_pipe.routing_table (
    rout_id TEXT PRIMARY KEY,
    device_id TEXT,
    doctor_id TEXT
);

CREATE TABLE IF NOT EXISTS fast_pipe.records (
    patient_id TEXT NOT NULL,
    device_id  TEXT NOT NULL,
    ts         TIMESTAMP WITH TIME ZONE NOT NULL,
    heart_rate DOUBLE PRECISION,
    blood_pressure TEXT,
    blood_oxygen DOUBLE PRECISION,
    coordinates geo_point,
    PRIMARY KEY (patient_id, device_id, ts)
);
