<?php

session_start();

include "db.php";

$message = "";


if ($_SERVER["REQUEST_METHOD"] == "POST") {

    $username = $_POST["username"];
    $password = $_POST["password"];


    $stmt = $conn->prepare("
        SELECT
            user_id,
            username,
            password_hash,
            employee_id,
            role_id
        FROM users
        WHERE username = ?
    ");

    $stmt->bind_param("s", $username);

    $stmt->execute();

    $result = $stmt->get_result();


    if ($result->num_rows == 1) {

        $user = $result->fetch_assoc();


        if (password_verify($password, $user["password_hash"])) {

            $_SESSION["user_id"] = $user["user_id"];
            $_SESSION["username"] = $user["username"];
            $_SESSION["employee_id"] = $user["employee_id"];
            $_SESSION["role_id"] = $user["role_id"];


            header("Location: dashboard.php");

            exit();

        } else {

            $message = "Invalid username or password.";
        }

    } else {

        $message = "Invalid username or password.";
    }

    $stmt->close();
}

?>

<!DOCTYPE html>
<html>

<head>

    <title>Login - Ship Logistics</title>

    <link rel="stylesheet" href="style.css">

</head>


<body>


<div class="container">

    <h1>Ship Logistics Login</h1>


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


        <button type="submit">
            Login
        </button>


    </form>

</div>


</body>

</html>