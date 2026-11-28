<?php

include "db.php";

if (!isset($_SESSION["user_id"])) {
    header("Location: login.php");
    exit();
}

$message = "";


/* ADD SHIPMENT */

if ($_SERVER["REQUEST_METHOD"] == "POST") {

    $sender = trim($_POST["sender_name"]);
    $receiver = trim($_POST["receiver_name"]);
    $weight = floatval($_POST["weight"]);
    $cargo = trim($_POST["cargo_type"]);
    $booking_date = $_POST["booking_date"];
    $status = $_POST["current_status"];
    $ship_id = !empty($_POST["ship_id"])
        ? intval($_POST["ship_id"])
        : null;

    if (
        $sender != "" &&
        $receiver != "" &&
        $weight > 0 &&
        $cargo != "" &&
        $booking_date != "" &&
        $status != ""
    ) {

        $stmt = $conn->prepare(
            "INSERT INTO shipment
            (sender_name, receiver_name, weight, cargo_type,
             booking_date, current_status, ship_id)
            VALUES (?, ?, ?, ?, ?, ?, ?)"
        );

        $stmt->bind_param(
            "ssdsssi",
            $sender,
            $receiver,
            $weight,
            $cargo,
            $booking_date,
            $status,
            $ship_id
        );

        if ($stmt->execute()) {
            $message = "Shipment added successfully.";
        } else {
            $message = "Error: " . $stmt->error;
        }

        $stmt->close();

    } else {

        $message = "Please fill all required fields.";
    }
}


/* GET SHIPS */

$ships = $conn->query(
    "SELECT ship_id, name
     FROM ship
     ORDER BY name"
);


/* GET SHIPMENTS */

$result = $conn->query(
    "SELECT
        s.shipment_id,
        s.sender_name,
        s.receiver_name,
        s.weight,
        s.cargo_type,
        s.booking_date,
        s.current_status,
        sh.name AS ship_name
     FROM shipment s
     LEFT JOIN ship sh
        ON s.ship_id = sh.ship_id
     ORDER BY s.shipment_id"
);

?>

<!DOCTYPE html>
<html>

<head>

<title>Shipments - Ship Logistics</title>

<link rel="stylesheet" href="style.css">

</head>

<body>

<div class="navbar">

<h2>Ship Logistics</h2>

<div>

<a href="dashboard.php">Dashboard</a>
<a href="ships.php">Ships</a>
<a href="shipments.php">Shipments</a>
<a href="employees.php">Employees</a>
<a href="checkpoints.php">Checkpoints</a>
<a href="create_user.php">Create User</a>
<a href="logout.php">Logout</a>

</div>

</div>


<div class="container">

<h1>Shipments</h1>


<?php if ($message != "") { ?>

<p><?php echo htmlspecialchars($message); ?></p>

<?php } ?>


<h2>Add Shipment</h2>


<form method="POST">

<label>Sender Name:</label>

<input
type="text"
name="sender_name"
required
>

<br><br>


<label>Receiver Name:</label>

<input
type="text"
name="receiver_name"
required
>

<br><br>


<label>Weight:</label>

<input
type="number"
step="0.01"
min="0.01"
name="weight"
required
>

<br><br>


<label>Cargo Type:</label>

<input
type="text"
name="cargo_type"
required
>

<br><br>


<label>Booking Date:</label>

<input
type="date"
name="booking_date"
required
>

<br><br>


<label>Status:</label>

<select name="current_status" required>

<option value="">Select Status</option>
<option value="Booked">Booked</option>
<option value="In Transit">In Transit</option>
<option value="Delivered">Delivered</option>
<option value="Cancelled">Cancelled</option>

</select>

<br><br>


<label>Ship:</label>

<select name="ship_id">

<option value="">No Ship Assigned</option>

<?php while ($ship = $ships->fetch_assoc()) { ?>

<option value="<?php echo $ship["ship_id"]; ?>">

<?php echo htmlspecialchars($ship["name"]); ?>

</option>

<?php } ?>

</select>

<br><br>


<button type="submit">
Add Shipment
</button>

</form>


<h2>Shipment List</h2>


<table>

<tr>

<th>ID</th>
<th>Sender</th>
<th>Receiver</th>
<th>Weight</th>
<th>Cargo</th>
<th>Booking Date</th>
<th>Status</th>
<th>Ship</th>

</tr>


<?php while ($row = $result->fetch_assoc()) { ?>

<tr>

<td><?php echo $row["shipment_id"]; ?></td>

<td><?php echo htmlspecialchars($row["sender_name"]); ?></td>

<td><?php echo htmlspecialchars($row["receiver_name"]); ?></td>

<td><?php echo $row["weight"]; ?></td>

<td><?php echo htmlspecialchars($row["cargo_type"]); ?></td>

<td><?php echo $row["booking_date"]; ?></td>

<td><?php echo htmlspecialchars($row["current_status"]); ?></td>

<td>

<?php

echo $row["ship_name"]
    ? htmlspecialchars($row["ship_name"])
    : "Not Assigned";

?>

</td>

</tr>

<?php } ?>

</table>

</div>

</body>

</html>