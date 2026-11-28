<?php

session_start();

if (!isset($_SESSION["user_id"])) {
    header("Location: login.php");
    exit();
}

if ($_SESSION["role_id"] != 1) {
    die("Access denied. Admin only.");
}

include "db.php";

$message = "";


/* Create user */

if ($_SERVER["REQUEST_METHOD"] == "POST") {

    $username = $_POST["username"];
    $password = $_POST["password"];
    $employee_id = $_POST["employee_id"];
    $role_id = $_POST["role_id"];

    if (
        !empty($username) &&
        !empty($password) &&
        !empty($employee_id) &&
        !empty($role_id)
    ) {

        $password_hash = password_hash($password, PASSWORD_DEFAULT);

        $stmt = $conn->prepare("
            INSERT INTO users
            (username, password_hash, employee_id, role_id)
            VALUES (?, ?, ?, ?)
        ");

        $stmt->bind_param(
            "ssii",
            $username,
            $password_hash,
            $employee_id,
            $role_id
        );

        if ($stmt->execute()) {

            $message = "User account created successfully.";

        } else {

            $message = "Error: " . $stmt->error;
        }

        $stmt->close();
    }
}


/* Get employees */

$employees = $conn->query("
    SELECT employee_id, employee_name
    FROM employees
    ORDER BY employee_id
");


/* Get roles */

$roles = $conn->query("
    SELECT role_id, role_name
    FROM roles
    ORDER BY role_id
");

?>

<!DOCTYPE html>
<html>

<head>

    <title>Create User - Ship Logistics</title>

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

    </div>

</div>


<div class="container">

    <h1>Create User Account</h1>


    <?php if (!empty($message)) { ?>

        <p><?php echo $message; ?></p>

    <?php } ?>


    <form method="POST">


        <label>Username:</label>

        <input
            type="text"
            name="username"
            required
        >


        <br><br>


        <label>Password:</label>

        <input
            type="password"
            name="password"
            required
        >


        <br><br>


        <label>Employee:</label>

        <select name="employee_id" required>

            <option value="">Select Employee</option>

            <?php while ($employee = $employees->fetch_assoc()) { ?>

                <option value="<?php echo $employee['employee_id']; ?>">

                    <?php echo $employee['employee_name']; ?>

                </option>

            <?php } ?>

        </select>


        <br><br>


        <label>Role:</label>

        <select name="role_id" required>

            <option value="">Select Role</option>

            <?php while ($role = $roles->fetch_assoc()) { ?>

                <option value="<?php echo $role['role_id']; ?>">

                    <?php echo $role['role_name']; ?>

                </option>

            <?php } ?>

        </select>


        <br><br>


        <button type="submit">
            Create User
        </button>


    </form>

</div>


</body>

</html>