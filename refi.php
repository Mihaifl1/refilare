<?php
$servername = "localhost";
$username = "OEL";
$password = "OEL";
$dbname = "refilatrice";

$conn = new mysqli($servername, $username, $password, $dbname);

if ($conn->connect_error) {
    die("Database Error: " . $conn->connect_error);
}

if (!empty($_POST['ref']) && !empty($_POST['act'])) {

    $ref = intval($_POST['ref']);    // refilatrice 1,2,3...
    $act = $_POST['act'];            // actiune: apasat, start, stop etc.

    $sql = "INSERT INTO log_refilatrice (refilatrice_nr, actiune, data_ora)
            VALUES ($ref, '$act', NOW())";

    if ($conn->query($sql) === TRUE) {
        echo "OK";
    } else {
        echo "ERR: " . $conn->error;
    }
}

$conn->close();
?>
