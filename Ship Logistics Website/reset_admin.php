<?php

include "db.php";

$new_password = "hashim12";

$new_hash = password_hash($new_password, PASSWORD_DEFAULT);

$stmt = $conn->prepare("
    UPDATE users
    SET password_hash = ?
    WHERE username = 'hashim'
");

$stmt->bind_param("s", $new_hash);

if ($stmt->execute()) {
    echo "Admin password reset successfully.";
} else {
    echo "Password reset failed: " . $stmt->error;
}

$stmt->close();

?>