CREATE TABLE students (
    id INTEGER NOT NULL,
    students_name TEXT NOT NULL,
    PRIMARY KEY(id)
);

CREATE TABLE house (
    id INTEGER NOT NULL,
    house_name TEXT NOT NULL,
    head TEXT NOT NULL,
    PRIMARY KEY(id)
);

CREATE TABLE house_assing (
    students_id INTEGER NOT NULL,
    house TEXT,
    PRIMARY KEY(students_id)
);
