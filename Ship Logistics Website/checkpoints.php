<?php

include "db.php";

if (!isset($_SESSION["user_id"])) {
    header("Location: login.php");
    exit();
}

$message = "";

/* ADD CHECKPOINT */

if ($_SERVER["REQUEST_METHOD"] == "POST") {

    $port_id = intval($_POST["port_id"]);
    $shipment_id = intval($_POST["shipment_id"]);
    $status = $_POST["status"];
    $departure_time = !empty($_POST["departure_time"])
        ? $_POST["departure_time"]
        : null;
    $arrival_time = !empty($_POST["arrival_time"])
        ? $_POST["arrival_time"]
        : null;

    if ($port_id > 0 && $shipment_id > 0 && $status != "") {

        $stmt = $conn->prepare(
            "INSERT INTO checkpoint
            (departure_time, arrival_time, status, port_id, shipment_id)
            VALUES (?, ?, ?, ?, ?)"
        );

        $stmt->bind_param(
            "sssii",
            $departure_time,
            $arrival_time,
            $status,
            $port_id,
            $shipment_id
        );

        if ($stmt->execute()) {
            $message = "Checkpoint added successfully.";
        } else {
            $message = "Error: " . $stmt->error;
        }

        $stmt->close();

    } else {

        $message = "Please fill all required fields.";
    }
}


/* GET PORTS */

$ports = $conn->query(
    "SELECT port_id, port_name
     FROM port
     ORDER BY port_name"
);


/* GET SHIPMENTS */

$shipments = $conn->query(
    "SELECT shipment_id, sender_name, receiver_name
     FROM shipment
     ORDER BY shipment_id"
);


/* GET CHECKPOINTS */

$checkpoints = $conn->query(
    "SELECT
        c.checkpoint_id,
        c.departure_time,
        c.arrival_time,
        c.status,
        p.port_name,
        c.shipment_id
     FROM checkpoint c
     JOIN port p
        ON c.port_id = p.port_id
     ORDER BY c.checkpoint_id"
);

?>

<!DOCTYPE html>
<html>

<head>

<title>Checkpoints - Ship Logistics</title>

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
<a href="create_user.php">Create User</a>
<a href="logout.php">Logout</a>

</div>

</div>


<div class="container">

<h1>Checkpoints</h1>


<?php if ($message != "") { ?>

<p><?php echo htmlspecialchars($message); ?></p>

<?php } ?>


<h2>Add Checkpoint</h2>


<form method="POST">

<label>Port:</label>

<select name="port_id" required>

<option value="">Select Port</option>

<?php while ($port = $ports->fetch_assoc()) { ?>

<option value="<?php echo $port["port_id"]; ?>">

<?php echo htmlspecialchars($port["port_name"]); ?>

</option>

<?php } ?>

</select>

<br><br>


<label>Shipment:</label>

<select name="shipment_id" required>

<option value="">Select Shipment</option>

<?php while ($shipment = $shipments->fetch_assoc()) { ?>

<option value="<?php echo $shipment["shipment_id"]; ?>">

Shipment <?php echo $shipment["shipment_id"]; ?>

-

<?php echo htmlspecialchars($shipment["sender_name"]); ?>

to

<?php echo htmlspecialchars($shipment["receiver_name"]); ?>

</option>

<?php } ?>

</select>

<br><br>


<label>Status:</label>

<select name="status" required>

<option value="">Select Status</option>
<option value="Scheduled">Scheduled</option>
<option value="Arrived">Arrived</option>
<option value="Departed">Departed</option>
<option value="Delayed">Delayed</option>

</select>

<br><br>


<label>Departure Time:</label>

<input type="datetime-local" name="departure_time">

<br><br>


<label>Arrival Time:</label>

<input type="datetime-local" name="arrival_time">

<br><br>


<button type="submit">
Add Checkpoint
</button>

</form>


<h2>Checkpoint List</h2>


<table>

<tr>

<th>ID</th>
<th>Port</th>
<th>Shipment</th>
<th>Status</th>
<th>Departure</th>
<th>Arrival</th>

</tr>


<?php while ($row = $checkpoints->fetch_assoc()) { ?>

<tr>

<td><?php echo $row["checkpoint_id"]; ?></td>

<td><?php echo htmlspecialchars($row["port_name"]); ?></td>

<td><?php echo $row["shipment_id"]; ?></td>

<td><?php echo htmlspecialchars($row["status"]); ?></td>

<td><?php echo $row["departure_time"] ?? "-"; ?></td>

<td><?php echo $row["arrival_time"] ?? "-"; ?></td>

</tr>

<?php } ?>

</table>

</div>

</body>

</html>