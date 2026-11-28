<?php

session_start();

if (!isset($_SESSION["user_id"])) {
    header("Location: login.php");
    exit();
}

include "db.php";

$ships = $conn->query("SELECT COUNT(*) AS total FROM ship");
$employees = $conn->query("SELECT COUNT(*) AS total FROM employees");
$shipments = $conn->query("SELECT COUNT(*) AS total FROM shipment");
$checkpoints = $conn->query("SELECT COUNT(*) AS total FROM checkpoint");

$ship_count = $ships->fetch_assoc()["total"];
$employee_count = $employees->fetch_assoc()["total"];
$shipment_count = $shipments->fetch_assoc()["total"];
$checkpoint_count = $checkpoints->fetch_assoc()["total"];

?>

<!DOCTYPE html>
<html>

<head>

    <title>Dashboard - Ship Logistics</title>

    <link rel="stylesheet" href="style.css">

</head>

<body>

<div class="navbar">

    <h2>Ship Logistics</h2>

    <div>

        <a href="dashboard.php">Dashboard</a>
        <a href="ships.php">Ships</a>
        <a href="employees.php">Employees</a>
        <a href="checkpoints.php">Checkpoints</a>
        <a href="logout.php">Logout</a>
        <a href="shipments.php">Shipments</a>

    </div>

</div>

<div class="container">
<h1>Ship Logistics Dashboard</h1>

<?php if (isset($_SESSION["username"])) { ?>

    <p>
        Welcome, <?php echo $_SESSION["username"]; ?>.
    </p>

<?php } else { ?>

    <p>
        Welcome to the Ship Logistics Management System.
    </p>

<?php } ?>

    <div class="cards">

        <div class="card">
            <h2><?php echo $ship_count; ?></h2>
            <p>Total Ships</p>
        </div>

        <div class="card">
            <h2><?php echo $employee_count; ?></h2>
            <p>Total Employees</p>
        </div>

        <div class="card">
            <h2><?php echo $shipment_count; ?></h2>
            <p>Total Shipments</p>
        </div>

        <div class="card">
            <h2><?php echo $checkpoint_count; ?></h2>
            <p>Total Checkpoints</p>
        </div>

    </div>

</div>

</body>

</html>