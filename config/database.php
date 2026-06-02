<?php

$dbHost = "localhost";
$dbUser = "root";
$dbPass = "";
$dbName = "datalogger";

$conn = mysqli_connect($dbHost, $dbUser, $dbPass, $dbName);

if (!$conn) {
    die("Koneksi Gagal: " . mysqli_connect_error());
}

date_default_timezone_set('Asia/Jakarta');
?>