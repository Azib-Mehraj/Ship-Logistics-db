<?php

include "db.php";

if (!isset($_SESSION["user_id"])) {
    header("Location: login.php");
    exit();
}

$message = "";


/* ADD EMPLOYEE */

if ($_SERVER["REQUEST_METHOD"] == "POST" && isset($_POST["add_employee"])) {

    $employee_name = trim($_POST["employee_name"]);

    if ($employee_name == "") {

        $message = "Employee name is required.";

    } else {

        $stmt = $conn->prepare(
            "INSERT INTO employees (employee_name)
             VALUES (?)"
        );

        $stmt->bind_param("s", $employee_name);

        if ($stmt->execute()) {

            $message = "Employee added successfully.";

        } else {

            $message = "Error: " . $stmt->error;
        }

        $stmt->close();
    }
}


/* DELETE EMPLOYEE */

if ($_SERVER["REQUEST_METHOD"] == "POST" && isset($_POST["delete_employee"])) {

    $employee_id = intval($_POST["employee_id"]);

    $stmt = $conn->prepare(
        "DELETE FROM employees
         WHERE employee_id = ?"
    );

    $stmt->bind_param("i", $employee_id);

    if ($stmt->execute()) {

        $message = "Employee deleted successfully.";

    } else {

        $message = "Cannot delete this employee. They may be assigned to a ship or user account.";
    }

    $stmt->close();
}


/* GET EMPLOYEES */

$result = $conn->query(
    "SELECT employee_id, employee_name
     FROM employees
     ORDER BY employee_id"
);

?>

<!DOCTYPE html>
<html>

<head>

    <title>Employees - Ship Logistics</title>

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

    <h1>Employees</h1>


    <?php if ($message != "") { ?>

        <p>
            <?php echo htmlspecialchars($message); ?>
        </p>

    <?php } ?>


    <h2>Add Employee</h2>


    <form method="POST">

        <input
            type="text"
            name="employee_name"
            placeholder="Enter employee name"
            required
        >

        <button
            type="submit"
            name="add_employee"
        >
            Add Employee
        </button>

    </form>


    <h2>Employee List</h2>


    <table>

        <tr>

            <th>Employee ID</th>
            <th>Employee Name</th>
            <th>Action</th>

        </tr>


        <?php while ($employee = $result->fetch_assoc()) { ?>

        <tr>

            <td>
                <?php echo $employee["employee_id"]; ?>
            </td>

            <td>
                <?php echo htmlspecialchars($employee["employee_name"]); ?>
            </td>

            <td>

                <form method="POST">

                    <input
                        type="hidden"
                        name="employee_id"
                        value="<?php echo $employee["employee_id"]; ?>"
                    >

                    <button
                        type="submit"
                        name="delete_employee"
                        onclick="return confirm('Delete this employee?');"
                    >
                        Delete
                    </button>

                </form>

            </td>

        </tr>

        <?php } ?>

    </table>

</div>

</body>

</html>