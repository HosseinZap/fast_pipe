CREATE TABLE IF NOT EXISTS fast_pipe.[HOSPITAL](
    hospital_id uuid PRIMARY KEY,
    locat nvarchar(4000),
    phone varchar(20),
);

CREATE TABLE IF NOT EXISTS fast_pipe.[DOCTORS](
        doctor_id uuid PRIMARY KEY,
        hospital_id uuid,
        full_name nvarchar(30),
        speciality nvarchar(40),
        phone varchar(20)
);
CREATE TABLE IF NOT EXISTS fast_pipe.[PATIENT](
        patient_id uuid PRIMARY KEY,
        patient_name nvarchar(30),
        phone varchar(20),
        gov_id varchar(12)
);
CREATE TABLE IF NOT EXISTS fast_pipe.[DEVICE](
    device_id uuid PRIMARY KEY,
    device_name VARCHAR(20),
    device_type VARCHAR(10),
    device_status BOOLEAN
);
CREATE TABLE IF NOT EXISTS fast_pipe.[ROUTING TABLE](
    rout_id uuid PRIMARY KEY,
    device_id uuid,
    doctor_id uuid,
);
CREATE TABLE IF NOT EXISTS fast_pipe.[RECORDS](
    patient_id uuid NOT NULL,
    device_id uuid NOT NULL,
    ts TIMESTAMP WITH tIME ZONE NOT NULL,
    heart_rate DOUBLE PRECISION,
    blood_pressure varchar(10),
    blood_oxygen DOUBLE PRECISION,
    coordinantes GEO_POINT,


);
