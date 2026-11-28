<?php

include "db.php";

if (!isset($_SESSION["user_id"])) {
    header("Location: login.php");
    exit();
}

$message = "";

/* ADD SHIP */
if ($_SERVER["REQUEST_METHOD"] == "POST") {

    $name = trim($_POST["name"]);
    $imo = trim($_POST["uq_imo"]);
    $route_id = intval($_POST["route_id"]);

    if ($name == "" || $imo == "" || $route_id == 0) {

        $message = "Please fill all fields.";

    } elseif (!preg_match("/^[0-9]{7}$/", $imo)) {

        $message = "IMO Number must contain exactly 7 digits.";

    } else {

        $stmt = $conn->prepare(
            "INSERT INTO ship (name, uq_imo, route_id)
             VALUES (?, ?, ?)"
        );

        $stmt->bind_param("ssi", $name, $imo, $route_id);

        if ($stmt->execute()) {
            $message = "Ship added successfully.";
        } else {
            $message = "Error: " . $stmt->error;
        }

        $stmt->close();
    }
}

/* GET ROUTES */
$routes = $conn->query(
    "SELECT route_id, route_name
     FROM route
     ORDER BY route_id"
);

/* GET SHIPS */
$ships = $conn->query(
    "SELECT
        s.ship_id,
        s.name,
        s.uq_imo,
        r.route_name
     FROM ship s
     LEFT JOIN route r
        ON s.route_id = r.route_id
     ORDER BY s.ship_id"
);

?>

<!DOCTYPE html>
<html>

<head>

    <title>Ships - Ship Logistics</title>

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

    <h1>Ships</h1>


    <?php if ($message != "") { ?>

        <p>
            <?php echo htmlspecialchars($message); ?>
        </p>

    <?php } ?>


    <h2>Add Ship</h2>

    <form method="POST">

        <label>Ship Name:</label>

        <input
            type="text"
            name="name"
            required
        >

        <br><br>


        <label>IMO Number:</label>

        <input
            type="text"
            name="uq_imo"
            maxlength="7"
            pattern="[0-9]{7}"
            required
        >

        <br><br>


        <label>Route:</label>

        <select name="route_id" required>

            <option value="">
                Select Route
            </option>

            <?php while ($route = $routes->fetch_assoc()) { ?>

                <option value="<?php echo $route["route_id"]; ?>">

                    <?php echo htmlspecialchars($route["route_name"]); ?>

                </option>

            <?php } ?>

        </select>

        <br><br>


        <button type="submit">
            Add Ship
        </button>

    </form>


    <h2>Ship List</h2>

    <table>

        <tr>

            <th>Ship ID</th>
            <th>Ship Name</th>
            <th>IMO Number</th>
            <th>Route</th>

        </tr>


        <?php while ($ship = $ships->fetch_assoc()) { ?>

        <tr>

            <td>
                <?php echo $ship["ship_id"]; ?>
            </td>

            <td>
                <?php echo htmlspecialchars($ship["name"]); ?>
            </td>

            <td>
                <?php echo htmlspecialchars($ship["uq_imo"]); ?>
            </td>

            <td>
                <?php
                echo $ship["route_name"]
                    ? htmlspecialchars($ship["route_name"])
                    : "Not Assigned";
                ?>
            </td>

        </tr>

        <?php } ?>

    </table>

</div>

</body>

</html>