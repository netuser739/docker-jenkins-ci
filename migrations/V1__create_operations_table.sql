CREATE TABLE operations (
    id SERIAL PRIMARY KEY,
    operation VARCHAR(50) NOT NULL,
    operand_a INTEGER NOT NULL,
    operand_b INTEGER NOT NULL,
    result INTEGER NOT NULL,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);